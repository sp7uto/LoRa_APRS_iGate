#include "callsign_input_validation.h"
#include <cassert>
#include <string>
int main() {
    using callsign_input::valid;
    for (const char* s : {"SP7UTO-10","sp7uto-10","N0CALL-10","WLNK-1","TACTICAL"}) assert(valid(std::string(s)));
    for (const char* s : {"SP7 UTO-10"," SP7UTO-10","SP7UTO-10 ","SP7UTO -10","SP7UTO- 10","SP7\tUTO","SP7\nUTO","SP7\rUTO","SP7\xc2\xa0UTO","SP7\xe2\x80\x8bUTO","SP7UTO,10",""}) assert(!valid(std::string(s)));
    assert(!valid(std::string("SP7\0UTO",7)));
    assert(valid(std::string(""),true));
    assert(!valid(std::string(" "),true));
}
