#ifndef RTSCHED_IO_CSVIO_HPP
#define RTSCHED_IO_CSVIO_HPP

#include <string>
#include <vector>
#include "generator/TaskGenerator.hpp"
#include "model/Task.hpp"

namespace rts {

// Writes the task set as CSV. The generator settings (seed, U, ...)
// go into "# key=value" comment lines so the set can be reproduced.
// Returns false if the file cannot be opened.
bool writeTaskSet(std::string path, std::vector<Task>& tasks,
                  GeneratorConfig& cfg, int attempts);

// Reads a task set written by writeTaskSet ("#" lines are skipped).
// Returns false and fills `error` if something is wrong.
bool readTaskSet(std::string path, std::vector<Task>& tasks, std::string& error);

} // namespace rts

#endif