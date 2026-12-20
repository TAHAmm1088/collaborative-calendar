#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

using namespace std;

class CustomException : public runtime_error {
public:
    explicit CustomException(const string &message) : runtime_error(message) {}
};

class BadRequestException : public CustomException {
public:
    BadRequestException() : CustomException("Bad Request") {}
    explicit BadRequestException(const string &details) : CustomException("Bad Request: " + details) {}
};

class NotFoundException : public CustomException {
public:
    NotFoundException() : CustomException("Not Found") {}
    explicit NotFoundException(const string &details) : CustomException("Not Found: " + details) {}
};

class PermissionDeniedException : public CustomException {
public:
    PermissionDeniedException() : CustomException("Permission Denied") {}
    explicit PermissionDeniedException(const string &details) : CustomException("Permission Denied: " + details) {}
};

class OverlapException : public CustomException {
public:
    OverlapException() : CustomException("Overlap") {}
};

class HolidayFoundException : public CustomException {
public:
    HolidayFoundException() : CustomException("Holiday Found") {}
};

class EmptyListException : public CustomException {
public:
    EmptyListException() : CustomException("Empty") {}
};

#endif