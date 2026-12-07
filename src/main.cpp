#include <pqxx/pqxx>

#include <cstdlib>
#include <iostream>
#include <string>

static std::string env_or(const char* key, const char* fallback) {
  const char* value = std::getenv(key);
  return value != nullptr ? value : fallback;
}

int main() {
  try {
    const std::string conn_str =
        "host=" + env_or("POSTGRES_HOST", "localhost") +
        " port=" + env_or("POSTGRES_PORT", "5432") +
        " dbname=" + env_or("POSTGRES_DB", "sis_db") +
        " user=" + env_or("POSTGRES_USER", "sis_user") +
        " password=" + env_or("POSTGRES_PASSWORD", "");

    pqxx::connection conn(conn_str);
    pqxx::work tx(conn);
    const pqxx::result res = tx.exec("SELECT version()");
    tx.commit();

    std::cout << "Connected to PostgreSQL: " << res[0][0].c_str() << "\n";
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
}
