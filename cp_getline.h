#ifndef NHF2_CP_GETLINE_H
#define NHF2_CP_GETLINE_H

#include <iostream>
#include <string>

namespace cp {  // cross-platform getline
    inline std::istream& getline(std::istream& is, std::string& str) {
        std::getline(is, str);
        if (str.size() && *str.rbegin() == '\r')
            str.erase(str.size()-1);
        return is;
    }
}

#endif //NHF2_CP_GETLINE_H
