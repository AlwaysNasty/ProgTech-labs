#ifndef LAB_EXCEPTION_H
#define LAB_EXCEPTION_H

#include <stdexcept>
#include <string>

class LabException : public std::runtime_error {
public:
    explicit LabException(const std::string& message);
};

#endif
