#include "RWReader.hpp"

#include <cstdio>
#include <cctype>
#include <utility>

using namespace RW ;

// Private Functions
std::string Reader::trimSpace(const std::string name) {
    size_t start = 0 ;
    size_t end = name.size() ;
    
    // Strip space before string
    while (start < end && std::isspace((unsigned char) name[start])) ++start ; 
    // Strip space after string
    while (end > start && std::isspace((unsigned char) name[end - 1])) --end ;
    
    return name.substr(start, end - start) ;
}

std::string Reader::resolvePath(const std::string path) const noexcept {
    return (path.empty() ? defaultPath : path) ;
}

Reader &Reader::splitComment(std::string &line) {
    auto pos = line.find('#') ;
    
    // Returns if comments didn't found
    if (pos == std::string::npos) return *this ;
    
    
    
    return *this ;
}


// Constructor
Reader::Reader(std::string defaultPath) noexcept : defaultPath(std::move(defaultPath)) {}

// Getter

int Reader::getValue(const std::string name) noexcept {
    auto it = data.find(name) ;
    return (it == data.end()) ? 0 : it ->second ;
}

bool Reader::isExist(const std::string name) noexcept {
    return (data.find(name) != data.end()) ;
}

std::string Reader::getError() const noexcept {
    return errorBuffer ;
}

// Setter

bool Reader::setValue(const std::string name, const int value) {
    data[name] = value ;
    return true ;
}

Reader &Reader::setDefaultPath(const std::string path) noexcept {
    if (path.empty()) {
        printf("Provided path is empty [%s - %d]\n", __FUNCTION__, __LINE__) ;
        return *this ;
    }
    
    defaultPath = path ;
    return *this ;
}

Reader &Reader::setError(std::string cause) noexcept {
    errorBuffer = std::move(cause) ;
    return *this ;
}

// Functions

bool Reader::load(const std::string path) {
    std::string p = resolvePath(path) ;
    if (p.empty()) {
        setError("Path is empty, either provide path or call setDefaultPath()") ;
        return false ;
    }
    
    FILE *file = fopen(p.c_str(), "r") ;
    if (!file) {
        setError("Failed to open [" + p + "]: ") ;
        perror("fopen") ;
    }
    
    
    
    return true ;
}

bool Reader::save(const std::string path, bool override) {
    
    return false ;
}













