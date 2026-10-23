#ifndef LOX_LOX_H
#define LOX_LOX_H

#include <string>

extern bool hadError;

void error(int line, const std::string& message);
void report(int line, const std::string& where, const std::string& message);

#endif // !LOX_LOX_H
