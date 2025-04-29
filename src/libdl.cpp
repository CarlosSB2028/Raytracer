/*
** EPITECH PROJECT, 2025
** libdl.cpp
** File description:
** _
*/

#include "../includes/libdl.hpp"
#include <iostream>
#include <mutex>

namespace {
    std::mutex libdlMutex;
    std::set<void *> loadedHandles;
}      // namespace

void logLibraryOpened(void *handle, const std::string &file)
{
    std::cerr << "Opened library: " << file << " (handle: " << handle
              << ")\n";
}

void logLibraryOpenFailed(const std::string &file)
{
    std::cerr << "Failed to open library: " << file << " - "
              << dlerror() << "\n";
}

Libdl::Libdl(const std::string file, int mode)
{
    std::lock_guard<std::mutex> lock(libdlMutex);
    handle = dlopen(file.c_str(), mode);

    if (handle) {
        loadedHandles.insert(handle);
        logLibraryOpened(handle, file);
    } else {
        logLibraryOpenFailed(file);
    }
}

bool Libdl::isHandleClosed()
{
    if (loadedHandles.find(handle) == loadedHandles.end()) {
        std::cerr << "Handle already closed, skipping dlclose: "
                  << handle << std::endl;
        return true;
    }
    return false;
}

void Libdl::logHandleClosing()
{
    std::cerr << "Closing library handle in Libdl destructor: "
              << handle << std::endl;
}

int Libdl::performDlclose()
{
    int result = dlclose(handle);
    std::cerr << "dlclose result: " << result << std::endl;
    return result;
}

bool Libdl::processDlcloseResult(int result)
{
    if (result == 0) {
        loadedHandles.erase(handle);
        return true;
    } else {
        std::cerr << "Failed to close library: " << dlerror()
                  << std::endl;
        return false;
    }
}

bool Libdl::closeHandle()
{
    if (isHandleClosed()) {
        return false;
    }

    logHandleClosing();
    int result = performDlclose();
    return processDlcloseResult(result);
}

void logDestructorCompleted()
{
    std::cerr << "Libdl destructor completed\n";
}

void logDestructorError(const std::exception &e)
{
    std::cerr << "Error in Libdl destructor: " << e.what()
              << std::endl;
}

void logUnknownDestructorError()
{
    std::cerr << "Unknown error in Libdl destructor" << std::endl;
}

Libdl::~Libdl()
{
    try {
        if (handle) {
            std::lock_guard<std::mutex> lock(libdlMutex);
            closeHandle();
            handle = nullptr;
        }
        logDestructorCompleted();
    } catch (const std::exception &e) {
        logDestructorError(e);
    } catch (...) {
        logUnknownDestructorError();
    }
}

void *Libdl::getHandle()
{
    return handle;
}

void *Libdl::libdlsym(const char *symbol)
{
    if (!handle) {
        std::cerr << "Attempt to use dlsym on null handle"
                  << std::endl;
        return nullptr;
    }
    return dlsym(handle, symbol);
}

char *Libdl::libdlerror()
{
    return dlerror();
}
