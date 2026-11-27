#include "LabException.h"

LabException::LabException(const std::string& message) : std::runtime_error(message) {}
