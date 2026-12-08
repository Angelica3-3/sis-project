#include "student_repository.hpp"

#include <set>
#include <stdexcept>

namespace sis {

void StudentRepository::ensure_schema() {
  pqxx::work tx(conn_);
  tx.exec(
      "CREATE TABLE IF NOT EXISTS students ("
      "id INTEGER PRIMARY KEY, "
      "name VARCHAR(50) NOT NULL, "
      "surname VARCHAR(50) NOT NULL, "
      "department VARCHAR(20) NOT NULL, "
      "email VARCHAR(100) NOT NULL UNIQUE)");
  tx.commit();
}

void StudentRepository::add(const Student& student) {
  try {
    pqxx::work tx(conn_);
    tx.exec_params(
        "INSERT INTO students (id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id, student.name, student.surname, student.department,
        student.email);
    tx.commit();
  } catch (const pqxx::unique_violation&) {
    // The pqxx::work destructor already rolled the transaction back.
    throw std::runtime_error("A student with this ID or email already exists");
  }
}

std::vector<Student> StudentRepository::list() {
  pqxx::work tx(conn_);
  const pqxx::result rows = tx.exec(
      "SELECT id, name, surname, department, email FROM students ORDER BY id");
  tx.commit();

  std::vector<Student> students;
  for (const auto& row : rows) {
    students.push_back({row["id"].as<int>(), row["name"].as<std::string>(),
                        row["surname"].as<std::string>(),
                        row["department"].as<std::string>(),
                        row["email"].as<std::string>()});
  }
  return students;
}

bool StudentRepository::update(
    int id, const std::map<std::string, std::string>& fields) {
  // Column names come from a whitelist, so they are safe to put in the SQL.
  static const std::set<std::string> allowed = {"name", "surname", "department",
                                                "email"};
  try {
    pqxx::work tx(conn_);
    const pqxx::result found =
        tx.exec_params("SELECT 1 FROM students WHERE id = $1", id);
    if (found.empty()) {
      tx.abort();  // explicit rollback: nothing to update
      return false;
    }
    for (const auto& [column, value] : fields) {
      if (allowed.count(column) == 0) {
        throw std::invalid_argument("Unknown field: " + column);
      }
      tx.exec_params("UPDATE students SET " + column + " = $1 WHERE id = $2",
                     value, id);
    }
    tx.commit();
    return true;
  } catch (const pqxx::unique_violation&) {
    throw std::runtime_error("Another student already uses this email");
  }
}

bool StudentRepository::remove(int id) {
  pqxx::work tx(conn_);
  const pqxx::result result =
      tx.exec_params("DELETE FROM students WHERE id = $1", id);
  if (result.affected_rows() == 0) {
    tx.abort();
    return false;
  }
  tx.commit();
  return true;
}

}  // namespace sis
