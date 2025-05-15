/*
** EPITECH PROJECT, 2025
** RayTracerException.cpp
** File description:
** Implementation of RayTracer exceptions
*/

#include "RayTracerException.hpp"

RayTracerException::RayTracerException(const std::string &message)
    : message_(message) {
}

const char *RayTracerException::what() const noexcept {
    return message_.c_str();
}

std::string RayTracerException::getType() const noexcept {
    return "RayTracerException";
}

std::string RayTracerException::getMessage() const noexcept {
    return message_;
}

std::string RayTracerException::getFormattedMessage() const noexcept {
    return getType() + ": " + message_;
}
