#pragma once

#include <string>
#include <utility>
#include <ctime>

void flushLine();
std::tm stringToDate(const std::string &dateStr);
std::time_t toTimeT(const std::string &dateStr);
bool dateLess(const std::string &a, const std::string &b);
int daysBetween(const std::string &fromDate, const std::string &toDate);
std::string todayISO();
std::pair<std::string,double> chooseServiceType();
std::string chooseTimeSlot();

// Validation & text helpers (exposed for unit tests)
std::string trimWhitespace(const std::string &input);
std::string toLowercase(std::string s);
std::string normalizeStatus(const std::string &s);
bool isValidDate(const std::string &dateStr);

