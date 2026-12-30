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


// Constructor
Reader::Reader(std::string defaultPath) noexcept : defaultPath(std::move(defaultPath)) {}

// Getter

int Reader::getValue(const std::string name) noexcept {
    auto it = mapData.find(name) ;
    return (it == mapData.end()) ? 0 : it ->second ;
}

bool Reader::isExist(const std::string name) noexcept {
    return (mapData.find(name) != mapData.end()) ;
}

std::string Reader::getError() const noexcept {
    return errorBuffer ;
}

// Setter

bool Reader::setValue(const std::string name, const int value) {
    mapData[name] = value ;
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
    
    FILE *file = fopen(p.c_str(), "rb") ;
    if (!file) {
        setError("Failed to open [" + p + "]: ") ;
        perror("fopen") ;
    }
    
    
    // Get File Size
    fseek(file, 0, SEEK_END) ;
    size_t nFileSize = ftell(file) ;
    if (nFileSize < 0) {
        fclose(file) ;
        setError("ftell failed on: " + p) ;
        perror("ftell") ;
        return false ;
    }
    
    // Resetting file position
    fseek(file, 0, SEEK_SET) ;
    
    // Allocate
    char *pBuffer = new (std::nothrow) char[nFileSize + 1] ;
    if (!pBuffer) {
        setError("Failed to reserve enough meomry for size buffer file") ;
        return false ;
    }
    
    size_t nRead = fread(pBuffer, 1, nFileSize, file) ;
    // Cleanup
    if (file) [[likely]] {
        fclose(file) ;
        file = nullptr ;
    }
    
    pBuffer[nRead] = '\0' ; 
    
    // Parse line
    char *cursor = pBuffer ;
    while (*cursor) {
        
        // Find EOL (end of line)
        char *nl = cursor ;
        while (*nl && *nl != '\n') ++nl ;
        
        std::string line(cursor, nl - cursor) ;
        if (!line.empty() && line.back() == '\r') line.pop_back() ;
        
        // Skipping lines that contains comments (#)
        if (line.find('#') == std::string::npos) {
            auto equal = line.find('=') ;
            if (equal != std::string::npos) {
                std::string data = trimSpace(line.substr(0, equal)) ;
                std::string value = trimSpace(line.substr(equal + 1)) ;
                
                // Applying value if it's not empty
                if (!value.empty()) {
                    try {
                        size_t pos = 0 ;
                        int parsed = std::stoi(value, &pos) ;
                        if (pos == value.size()) {
                            mapData[data] = parsed ;
                        }
                    } catch(...) { // Invalid value, not integer
                        printf("Invalid value detected [%s - %d]\n"
                            "\tData: %s\n"
                            "\tValue: %s\n"
                            , __FUNCTION__, __LINE__, data.c_str(), value.c_str()
                        );
                    }
                }
            }
        }
        
        // Break while when EOF reached
        if (*nl == '\0') break ;
        cursor = nl + 1 ;
    }
    
    
    // Buffer Cleanup
    if (pBuffer) [[likely]] {
        delete[] pBuffer ;
        pBuffer = nullptr ;
    }
    
    return true ;
}

bool Reader::save(const std::string path, bool override) {
    std::string p = resolvePath(path) ;
    if (p.empty()) {
        
    }
    return false ;
}













