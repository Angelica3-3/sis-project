#include <gtest/gtest.h>

#include <string>

#include "validator.hpp"

TEST(ValidId, AcceptsPositiveNumber) {
  int id = 0;
  EXPECT_TRUE(sis::is_valid_id("1001", id));
  EXPECT_EQ(id, 1001);
}

TEST(ValidId, RejectsZero) {
  int id = 0;
  EXPECT_FALSE(sis::is_valid_id("0", id));
}

TEST(ValidId, RejectsNegativeAndLetters) {
  int id = 0;
  EXPECT_FALSE(sis::is_valid_id("-5", id));
  EXPECT_FALSE(sis::is_valid_id("12a", id));
  EXPECT_FALSE(sis::is_valid_id("abc", id));
}

TEST(ValidId, RejectsEmptyAndTooLong) {
  int id = 0;
  EXPECT_FALSE(sis::is_valid_id("", id));
  EXPECT_FALSE(sis::is_valid_id("1234567890", id));
}

TEST(ValidName, AcceptsNormalNames) {
  EXPECT_TRUE(sis::is_valid_name("Ali"));
  EXPECT_TRUE(sis::is_valid_name("Mary-Jane"));
  EXPECT_TRUE(sis::is_valid_name("O'Brien"));
}

TEST(ValidName, AcceptsNonAsciiLetters) {
  EXPECT_TRUE(sis::is_valid_name("Y\xC4\xB1lmaz"));  // Yilmaz with dotless i
}

TEST(ValidName, RejectsDigitsAndSymbols) {
  EXPECT_FALSE(sis::is_valid_name("R2D2"));
  EXPECT_FALSE(sis::is_valid_name("Ali;DROP"));
}

TEST(ValidName, RejectsEmptyLeadingSpaceAndTooLong) {
  EXPECT_FALSE(sis::is_valid_name(""));
  EXPECT_FALSE(sis::is_valid_name(" Ali"));
  EXPECT_FALSE(sis::is_valid_name(std::string(51, 'a')));
}

TEST(ValidDepartment, AcceptsCodes) {
  EXPECT_TRUE(sis::is_valid_department("CSE"));
  EXPECT_TRUE(sis::is_valid_department("COMP-ENG"));
}

TEST(ValidDepartment, RejectsTooShortOrTooLong) {
  EXPECT_FALSE(sis::is_valid_department("C"));
  EXPECT_FALSE(sis::is_valid_department(std::string(21, 'A')));
}

TEST(ValidDepartment, RejectsSpacesAndSymbols) {
  EXPECT_FALSE(sis::is_valid_department("CS E"));
  EXPECT_FALSE(sis::is_valid_department("CSE!"));
}

TEST(ValidEmail, AcceptsNormalEmails) {
  EXPECT_TRUE(sis::is_valid_email("ali@school.edu"));
  EXPECT_TRUE(sis::is_valid_email("ali.yilmaz+sis@stu.fbu.edu.tr"));
}

TEST(ValidEmail, RejectsMissingParts) {
  EXPECT_FALSE(sis::is_valid_email("ali@school"));
  EXPECT_FALSE(sis::is_valid_email("@school.edu"));
  EXPECT_FALSE(sis::is_valid_email("not-an-email"));
}

TEST(ValidEmail, RejectsSpacesAndShortTld) {
  EXPECT_FALSE(sis::is_valid_email("a b@school.edu"));
  EXPECT_FALSE(sis::is_valid_email("ali@school.e"));
}

TEST(ValidEmail, RejectsTooLong) {
  EXPECT_FALSE(sis::is_valid_email(std::string(95, 'a') + "@b.com"));
}

TEST(ValidEmail, RejectsEmpty) {
  EXPECT_FALSE(sis::is_valid_email(""));
}
