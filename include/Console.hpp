#pragma once

#include <string>
#include <vector>

namespace console {

void heading(const std::string& title);
void row(const std::string& label, const std::string& value);

std::string ask(const std::string& prompt);
int askNumber(const std::string& prompt, int min, int max);
int choose(const std::string& title, const std::vector<std::string>& options);

}
