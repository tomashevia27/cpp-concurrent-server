#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>

class ConnectionClosedException: public std::runtime_error {
public:
    ConnectionClosedException(): std::runtime_error("Socket cerrado por el cliente") {}
};

#endif  // EXCEPTIONS_H
