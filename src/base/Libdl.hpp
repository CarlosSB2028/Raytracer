/*
** EPITECH PROJECT, 2025
** libdl.hpp
** File description:
** _
*/

#ifndef LIBDL_HPP
#define LIBDL_HPP

#include <dlfcn.h>
#include <set>
#include <string>

/**
 * @class Libdl
 * @brief C++ wrapper around libdl functionality
 *
 * This class provides an object-oriented interface to the dynamic
 * library loading functions from libdl.
 */
class Libdl {
  public:
    /**
     * @brief Constructor - opens a dynamic library
     * @param file Path to the library file
     * @param mode Mode flags for dlopen
     */
    Libdl(const std::string file, int mode);

    /**
     * @brief Destructor - closes the library if open
     */
    ~Libdl();

    // Disable copy and move semantics
    Libdl(const Libdl &) = delete;
    Libdl &operator=(const Libdl &) = delete;
    Libdl(Libdl &&) = delete;
    Libdl &operator=(Libdl &&) = delete;

    /**
     * @brief Get a symbol from the library
     * @param symbol Symbol name to look up
     * @return Pointer to the symbol or nullptr if not found
     */
    void *libdlsym(const char *symbol);

    /**
     * @brief Get the last error from dlopen/dlsym operations
     * @return Error message string
     */
    char *libdlerror();

    /**
     * @brief Get the handle to the opened library
     * @return Library handle pointer
     */
    void *getHandle();

  private:
    /**
     * @brief Check if handle is already in the loaded set
     * @return true if handle is already closed, false otherwise
     */
    bool isHandleClosed();

    /**
     * @brief Log handle closing state
     */
    void logHandleClosing();

    /**
     * @brief Perform the actual dlclose operation
     * @return Result of dlclose operation
     */
    int performDlclose();

    /**
     * @brief Process dlclose result
     * @param result The result code from dlclose
     * @return true if successfully closed, false otherwise
     */
    bool processDlcloseResult(int result);

    /**
     * @brief Close the library handle
     * @return true if successfully closed, false otherwise
     */
    bool closeHandle();

    void *handle = nullptr;      ///< Handle to the opened library
};

#endif      // LIBDL_HPP
