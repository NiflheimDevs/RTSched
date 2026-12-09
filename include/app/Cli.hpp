#ifndef RTSCHED_APP_CLI_HPP
#define RTSCHED_APP_CLI_HPP

namespace rts {

// Runs the program with the command-line arguments from main.
// Returns the exit code: 0 = ok, 1 = generation or file error, 2 = wrong usage.
int runCli(int argc, char** argv);

} // namespace rts

#endif