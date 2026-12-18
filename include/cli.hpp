#ifndef SIS_CLI_HPP
#define SIS_CLI_HPP

#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace sis {

// Thrown when the command line is used incorrectly.
class UsageError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

using Options = std::map<std::string, std::string>;

// Parses "--key value" pairs. Only keys listed in "allowed" are accepted.
// Example: {"--id", "1001", "--name", "Ali"} -> {"id": "1001", "name": "Ali"}
Options parse_options(const std::vector<std::string>& args, const std::set<std::string>& allowed);

// Returns the value of a required option or throws UsageError.
std::string require_option(const Options& options, const std::string& key);

}  // namespace sis

#endif  // SIS_CLI_HPP
