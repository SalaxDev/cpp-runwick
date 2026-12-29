#ifndef RWREADER_HPP
#define RWREADER_HPP

#include <unordered_map> // or vector?
#include <string>

namespace RW {
    class Reader {
    private:
        // data holder
        std::unordered_map<std::string, int> data ;
        
        // strings
        std::string defaultPath ;
        std::string errorBuffer ;
        
        // Private Functions
        std::string trimSpace(const std::string name) ;
        std::string resolvePath(const std::string path) const noexcept ;
        
        Reader &splitComment(std::string &line) ;
        
    public:
        // Constructor
        Reader(std::string defaultPath = "") noexcept ;
        // Destructor
        ~Reader() = default ;
        
        // Getter
        int getValue(const std::string name) noexcept;
        bool isExist(const std::string name) noexcept ;
        std::string getError() const noexcept ;
        
        // Setter
        bool setValue(const std::string name, const int value) ;
        Reader &setDefaultPath(const std::string path) noexcept ;
        Reader &setError(std::string cause) noexcept ;
        
        // Functions
        bool load(const std::string path = "") ; // if path == empty, continue using defaultPath, if defaultPath is empty, log "Call setDefaultPath()"
        bool save(const std::string path = "", bool override = false) ; // same as Reader &load
    };
}

#endif // RWREADER_HPP