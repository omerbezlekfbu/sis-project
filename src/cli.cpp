#include "cli.hpp"

namespace sis {

Options parse_options(const std::vector<std::string>& args, const std::set<std::string>& allowed) {
    Options options;
    for (std::size_t i = 0; i < args.size(); i += 2) {
        const std::string& flag = args[i];
        if (flag.size() < 3 || flag.compare(0, 2, "--") != 0) {
            throw UsageError("expected an option like --id, got '" + flag + "'");
        }
        const std::string key = flag.substr(2);
        if (allowed.count(key) == 0) {
            throw UsageError("unknown option '" + flag + "'");
        }
        if (i + 1 >= args.size()) {
            throw UsageError("option '" + flag + "' needs a value");
        }
        if (options.count(key) != 0) {
            throw UsageError("option '" + flag + "' was given more than once");
        }
        options[key] = args[i + 1];
    }
    return options;
}

std::string require_option(const Options& options, const std::string& key) {
    const auto it = options.find(key);
    if (it == options.end()) {
        throw UsageError("missing required option --" + key);
    }
    return it->second;
}

}  // namespace sis
