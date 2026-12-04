// Args.cpp

#include "Args.h"
#include "Console.h"   // printError, printUsage

#include <cstdlib>     // std::exit
#include <iostream>
#include <string>
#include <vector>

namespace {

    // Prints a colored error and the usage line, then exits with status 1.
    // [[noreturn]] tells the compiler this function never returns.
    [[noreturn]] void fail(const std::string& msg) {
        printError(msg);
        printUsage();
        std::exit(1);
    }

    // "True" if the filename ends in .png, .jpg, .jpeg or .bmp, in any
    // capitalization. Only the text is checked
    bool isImageFile(const std::string& filename) {
        std::size_t dot = filename.find_last_of('.');
        if (dot == std::string::npos)
            return false;

        std::string ext = filename.substr(dot);   // ex ".PNG"
        for (char& c : ext)                       // make it lowercase
            if (c >= 'A' && c <= 'Z')
                c += 'a' - 'A';

        return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp";
    }

    // check, True for things like "-g" or "--blur"
    bool looksLikeOption(const std::string& s) {
        return s.size() >= 2 && s[0] == '-' && (s[1] < '0' || s[1] > '9');
    }

}  // namespace

// Reads argc/argv and returns a validated Args
Args Args::parse(int argc, char* argv[]) {
    Args args;

    // Copy argv[1..argc-1] into strings
    std::vector<std::string> tokens(argv + 1, argv + argc);

    if (tokens.empty())
        fail("input and output files are required");
    if (tokens.size() == 1)
        fail("output file is required");

    if (!isImageFile(tokens[0]))
        fail("input must be an image file (.png, .jpg, .jpeg, .bmp): '" + tokens[0] + "'");
    if (!isImageFile(tokens[1]))
        fail("output must be an image file (.png, .jpg, .jpeg, .bmp): '" + tokens[1] + "'");
    args.input = tokens[0];
    args.output = tokens[1];

    // checking every argument/token.
    // skips the input and output file names.
    // size_t causes no warnings compared to just using int
    for (std::size_t i = 2; i < tokens.size(); ++i) {
        const std::string& token = tokens[i];

        // Split "--brighten=20" into "--brighten" and "20".
        std::size_t eq = token.find('=');
        std::string flag = token.substr(0, eq);
        bool hasInline = (eq != std::string::npos);
        std::string inlineValue = hasInline ? token.substr(eq + 1) : "";

        // Options without a value compare the WHOLE token
        if (token == "--grayscale" || token == "-g") {
            args.order.push_back({"grayscale", 0});
        } else if (token == "--blur" || token == "-l") {
            args.order.push_back({"blur", 0});
        } else if (token == "--flipH" || token == "-h") {
            args.order.push_back({"flipH", 0});
        } else if (token == "--flipV" || token == "-v") {
            args.order.push_back({"flipV", 0});
        } else if (token == "--open") {
            args.open = true;
        } else if (flag == "--brighten" || flag == "-b" || flag == "--rotate" || flag == "-r") {
            // Find the value's text. after the '=', or in the next token.
            std::string text;
            if (hasInline) {
                text = inlineValue;   // empty fails below
            } else if (i + 1 >= tokens.size()) {
                fail("'" + flag + "' requires an integer value");
            } else if (looksLikeOption(tokens[i + 1])) {
                fail("'" + flag + "' expected a value but got option '" + tokens[i + 1] + "'");
            } else {
                text = tokens[++i];
            }

            // Convert the text to a number
            char* end = nullptr;
            long n = std::strtol(text.c_str(), &end, 10); //string to long
            if (text.empty() || *end != '\0')
                fail("invalid integer for '" + flag + "': '" + text + "'");

            if (flag == "--brighten" || flag == "-b") {
                if (n < -255 || n > 255)
                    fail("'" + flag + "' must be in [-255, 255]");
                args.order.push_back({"brighten", static_cast<int>(n)});
            } else {
                if (n != 0 && n != 90 && n != 180 && n != 270)
                    fail("'" + flag + "' must be one of {0, 90, 180, 270}");
                args.order.push_back({"rotate", static_cast<int>(n)});
            }
        } else {
            fail("unknown option '" + token + "'");
        }
    }

    return args;
}

// Prints the settings
void Args::print() const {
    std::cout << "INPUT   : " << input << "\n";
    std::cout << "OUTPUT  : " << output << "\n";

    std::cout << "ORDER   :";
    for (const Operation& op : order)
        std::cout << " " << op.label();
    std::cout << "\n";
}
