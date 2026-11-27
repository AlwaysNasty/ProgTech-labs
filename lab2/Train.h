#ifndef TRAIN_H
#define TRAIN_H

#include <iosfwd>
#include <string>

class TRAIN {
public:
    TRAIN();
    TRAIN(const std::string& destination, const std::string& number, const std::string& departure);
    TRAIN(const TRAIN& other);
    ~TRAIN();

    TRAIN& operator=(const TRAIN& other) = default;

    const std::string& getDestination() const;
    const std::string& getNumber() const;
    const std::string& getDeparture() const;

    void setDestination(const std::string& value);
    void setNumber(const std::string& value);
    void setDeparture(const std::string& value);

private:
    std::string destination;
    std::string number;
    std::string departure;
};

std::istream& operator>>(std::istream& in, TRAIN& train);
std::ostream& operator<<(std::ostream& out, const TRAIN& train);

#endif
