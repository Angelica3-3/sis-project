#pragma once

#include <string>

namespace sis {

// Parses a positive integer ID (max 9 digits). Returns false if invalid.
bool is_valid_id(const std::string& text, int& id_out);
bool is_valid_name(const std::string& text);
bool is_valid_department(const std::string& text);
bool is_valid_email(const std::string& text);

}  // namespace sis
