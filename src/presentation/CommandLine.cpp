#include "presentation/CommandLine.h"
#include <stdexcept>

CommandLineOptions CommandLine::parse(int argc, const char* const argv[]) {
    CommandLineOptions options;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--torus") {
            options.torus = true;
        } else if (arg.rfind("--", 0) == 0) {
            throw std::invalid_argument("unknown option " + arg);
        } else if (!options.filePath.empty()) {
            throw std::invalid_argument("only one board file can be given");
        } else {
            options.filePath = arg;
        }
    }
    return options;
}
