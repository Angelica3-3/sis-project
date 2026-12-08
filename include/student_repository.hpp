#pragma once

#include <pqxx/pqxx>

#include <map>
#include <string>
#include <vector>

namespace sis {

struct Student {
  int id;
  std::string name;
  std::string surname;
  std::string department;
  std::string email;
};

class StudentRepository {
 public:
  explicit StudentRepository(pqxx::connection& conn) : conn_(conn) {}

  void ensure_schema();
  // Throws std::runtime_error if the ID or email already exists.
  void add(const Student& student);
  std::vector<Student> list();
  // Returns false if the student does not exist (transaction rolled back).
  bool update(int id, const std::map<std::string, std::string>& fields);
  bool remove(int id);

 private:
  pqxx::connection& conn_;
};

}  // namespace sis
