#include <pqxx/pqxx>

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>

#include "logger.hpp"
#include "student_repository.hpp"
#include "validator.hpp"

namespace {

using Args = std::map<std::string, std::string>;

constexpr int kOk = 0;
constexpr int kError = 1;
constexpr int kUsage = 2;

std::string env_or(const char* key, const char* fallback) {
  const char* value = std::getenv(key);
  return value != nullptr ? value : fallback;
}

void usage() {
  std::cout
      << "Student Information System\n\n"
      << "Usage:\n"
      << "  sis add    --id N --name X --surname Y --dept D --email E\n"
      << "  sis list\n"
      << "  sis update --id N [--name X] [--surname Y] [--dept D] [--email E]\n"
      << "  sis delete --id N\n"
      << "  sis help\n";
}

bool parse_options(int argc, char** argv, Args& out) {
  for (int i = 2; i < argc; i += 2) {
    const std::string key = argv[i];
    if (key.rfind("--", 0) != 0 || i + 1 >= argc) {
      std::cerr << "Error: expected '--option value' near '" << key << "'\n";
      return false;
    }
    out[key.substr(2)] = argv[i + 1];
  }
  return true;
}

bool only_allowed(const Args& args, const std::set<std::string>& allowed) {
  for (const auto& [key, value] : args) {
    if (allowed.count(key) == 0) {
      std::cerr << "Error: unknown option --" << key << "\n";
      return false;
    }
  }
  return true;
}

bool read_id(const Args& args, int& id) {
  const auto it = args.find("id");
  if (it == args.end()) {
    std::cerr << "Error: --id is required\n";
    return false;
  }
  if (!sis::is_valid_id(it->second, id)) {
    std::cerr << "Error: ID must be a positive number (max 9 digits)\n";
    return false;
  }
  return true;
}

bool validate_field(const std::string& option, const std::string& value) {
  bool ok = true;
  if (option == "name" || option == "surname") {
    ok = sis::is_valid_name(value);
  } else if (option == "dept") {
    ok = sis::is_valid_department(value);
  } else if (option == "email") {
    ok = sis::is_valid_email(value);
  }
  if (!ok) {
    std::cerr << "Error: invalid value for --" << option << ": '" << value
              << "'\n";
  }
  return ok;
}

int cmd_add(sis::StudentRepository& repo, const Args& args) {
  if (!only_allowed(args, {"id", "name", "surname", "dept", "email"})) {
    return kUsage;
  }
  int id = 0;
  if (!read_id(args, id)) {
    return kUsage;
  }
  for (const char* required : {"name", "surname", "dept", "email"}) {
    const auto it = args.find(required);
    if (it == args.end()) {
      std::cerr << "Error: --" << required << " is required\n";
      return kUsage;
    }
    if (!validate_field(required, it->second)) {
      return kError;
    }
  }
  repo.add({id, args.at("name"), args.at("surname"), args.at("dept"),
            args.at("email")});
  sis::log("INFO", "added student " + std::to_string(id));
  std::cout << "Student " << id << " added.\n";
  return kOk;
}

int cmd_list(sis::StudentRepository& repo, const Args& args) {
  if (!only_allowed(args, {})) {
    return kUsage;
  }
  const auto students = repo.list();
  if (students.empty()) {
    std::cout << "No students found.\n";
    return kOk;
  }
  std::cout << std::left << std::setw(8) << "ID" << std::setw(16) << "NAME"
            << std::setw(16) << "SURNAME" << std::setw(8) << "DEPT"
            << "EMAIL\n";
  for (const auto& s : students) {
    std::cout << std::left << std::setw(8) << s.id << std::setw(16) << s.name
              << std::setw(16) << s.surname << std::setw(8) << s.department
              << s.email << "\n";
  }
  sis::log("INFO", "listed " + std::to_string(students.size()) + " students");
  return kOk;
}

int cmd_update(sis::StudentRepository& repo, const Args& args) {
  if (!only_allowed(args, {"id", "name", "surname", "dept", "email"})) {
    return kUsage;
  }
  int id = 0;
  if (!read_id(args, id)) {
    return kUsage;
  }
  std::map<std::string, std::string> fields;
  for (const auto& [option, value] : args) {
    if (option == "id") {
      continue;
    }
    if (!validate_field(option, value)) {
      return kError;
    }
    fields[option == "dept" ? "department" : option] = value;
  }
  if (fields.empty()) {
    std::cerr << "Error: give at least one field to update\n";
    return kUsage;
  }
  if (!repo.update(id, fields)) {
    std::cerr << "Error: student " << id << " not found\n";
    sis::log("WARN", "update failed, student not found: " + std::to_string(id));
    return kError;
  }
  sis::log("INFO", "updated student " + std::to_string(id));
  std::cout << "Student " << id << " updated.\n";
  return kOk;
}

int cmd_delete(sis::StudentRepository& repo, const Args& args) {
  if (!only_allowed(args, {"id"})) {
    return kUsage;
  }
  int id = 0;
  if (!read_id(args, id)) {
    return kUsage;
  }
  if (!repo.remove(id)) {
    std::cerr << "Error: student " << id << " not found\n";
    sis::log("WARN", "delete failed, student not found: " + std::to_string(id));
    return kError;
  }
  sis::log("INFO", "deleted student " + std::to_string(id));
  std::cout << "Student " << id << " deleted.\n";
  return kOk;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    usage();
    return kUsage;
  }
  const std::string command = argv[1];
  if (command == "help" || command == "--help" || command == "-h") {
    usage();
    return kOk;
  }

  Args args;
  if (!parse_options(argc, argv, args)) {
    return kUsage;
  }

  try {
    const std::string conn_str =
        "host=" + env_or("POSTGRES_HOST", "localhost") +
        " port=" + env_or("POSTGRES_PORT", "5432") +
        " dbname=" + env_or("POSTGRES_DB", "sis_db") +
        " user=" + env_or("POSTGRES_USER", "sis_user") +
        " password=" + env_or("POSTGRES_PASSWORD", "");

    pqxx::connection conn(conn_str);
    sis::StudentRepository repo(conn);
    repo.ensure_schema();

    if (command == "add") {
      return cmd_add(repo, args);
    }
    if (command == "list") {
      return cmd_list(repo, args);
    }
    if (command == "update") {
      return cmd_update(repo, args);
    }
    if (command == "delete") {
      return cmd_delete(repo, args);
    }
    std::cerr << "Error: unknown command '" << command << "'\n";
    usage();
    return kUsage;
  } catch (const std::exception& e) {
    sis::log("ERROR", e.what());
    std::cerr << "Error: " << e.what() << "\n";
    return kError;
  }
}
