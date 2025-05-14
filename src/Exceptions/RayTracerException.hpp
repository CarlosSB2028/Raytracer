/*
** EPITECH PROJECT, 2025
** RayTracerException.hpp
** File description:
** Exception handling for RayTracer project
*/

#ifndef RAYTRACER_EXCEPTION_HPP_
#define RAYTRACER_EXCEPTION_HPP_

#include <libconfig.h++>
#include <string>
#include "../../includes/Interface/IException.hpp"

/**
 * @class RayTracerException
 * @brief Base class for all RayTracer exceptions
 *
 * This class implements the IException interface and serves as
 * the base for all exception types in the RayTracer project.
 */
class RayTracerException : public IException {
   public:
    /**
     * @brief Constructor
     * @param message Error message
     */
    explicit RayTracerException(const std::string &message);

    /**
     * @brief Virtual destructor
     */
    virtual ~RayTracerException() noexcept override = default;

    /**
     * @brief Get the error message
     * @return C-style string containing the error message
     */
    const char *what() const noexcept override;

    /**
     * @brief Get the exception type name
     * @return Exception type as string
     */
    std::string getType() const noexcept override;

    /**
     * @brief Get the original error message
     * @return Original error message
     */
    std::string getMessage() const noexcept override;

    /**
     * @brief Get the formatted error message
     * @return Formatted message with type and details
     */
    std::string getFormattedMessage() const noexcept override;

   protected:
    std::string message_;
};

/**
 * @class ParserException
 * @brief Exception for parsing errors
 */
class ParserException : public RayTracerException {
   public:
    explicit ParserException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "ParserException";
    }
};

/**
 * @class FileException
 * @brief Exception for file operation errors
 */
class FileException : public RayTracerException {
   public:
    explicit FileException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "FileException";
    }
};

/**
 * @class MathException
 * @brief Exception for mathematical errors
 */
class MathException : public RayTracerException {
   public:
    explicit MathException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "MathException";
    }
};

/**
 * @class PluginException
 * @brief Exception for plugin-related errors
 */
class PluginException : public RayTracerException {
   public:
    explicit PluginException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "PluginException";
    }
};

/**
 * @class RenderingException
 * @brief Exception for rendering errors
 */
class RenderingException : public RayTracerException {
   public:
    explicit RenderingException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "RenderingException";
    }
};

/**
 * @class ConfigException
 * @brief Base class for configuration-related exceptions
 */
class ConfigException : public RayTracerException {
   public:
    explicit ConfigException(const std::string &message)
        : RayTracerException(message) {
    }
    std::string getType() const noexcept override {
        return "ConfigException";
    }
};

/**
 * @class SettingNotFoundException
 * @brief Exception for missing settings in configuration
 */
class SettingNotFoundException : public ConfigException {
   public:
    explicit SettingNotFoundException(const std::string &path)
        : ConfigException("Setting not found: " + path), path_(path) {
    }

    /**
     * @brief Constructor that converts from libconfig exception
     */
    explicit SettingNotFoundException(
        const libconfig::SettingNotFoundException &e)
        : ConfigException(e.getPath()), path_(e.getPath()) {
    }

    std::string getPath() const noexcept {
        return path_;
    }
    std::string getType() const noexcept override {
        return "SettingNotFoundException";
    }

   private:
    std::string path_;
};

/**
 * @class SettingTypeException
 * @brief Exception for type mismatches in configuration
 */
class SettingTypeException : public ConfigException {
   public:
    explicit SettingTypeException(const std::string &path)
        : ConfigException("Type mismatch for setting: " + path), path_(path) {
    }

    /**
     * @brief Constructor that converts from libconfig exception
     */
    explicit SettingTypeException(const libconfig::SettingTypeException &e)
        : ConfigException(e.getPath()), path_(e.getPath()) {
    }

    std::string getPath() const noexcept {
        return path_;
    }
    std::string getType() const noexcept override {
        return "SettingTypeException";
    }

   private:
    std::string path_;
};

/**
 * @class ParseException
 * @brief Exception for config parsing errors
 */
class ParseException : public ConfigException {
   public:
    ParseException(const std::string &file, int line, const std::string &error)
        : ConfigException("Parse error at " + file + ":" +
                          std::to_string(line) + " - " + error),
          file_(file),
          line_(line),
          error_(error) {
    }

    /**
     * @brief Constructor that converts from libconfig exception
     */
    explicit ParseException(const libconfig::ParseException &e)
        : ConfigException("Parse error at " + std::string(e.getFile()) + ":" +
                          std::to_string(e.getLine()) + " - " + e.getError()),
          file_(e.getFile()),
          line_(e.getLine()),
          error_(e.getError()) {
    }

    std::string getFile() const noexcept {
        return file_;
    }
    int getLine() const noexcept {
        return line_;
    }
    std::string getError() const noexcept {
        return error_;
    }
    std::string getType() const noexcept override {
        return "ParseException";
    }

   private:
    std::string file_;
    int line_;
    std::string error_;
};

#endif  // RAYTRACER_EXCEPTION_HPP_
