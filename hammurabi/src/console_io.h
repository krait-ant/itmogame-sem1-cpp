#ifndef HAMMURABI_SRC_CONSOLE_IO_H_
#define HAMMURABI_SRC_CONSOLE_IO_H_

#include <string>

namespace hammurabi
{
    class ConsoleIo
    {
        static void Write(const std::string& text);

        public:
            static bool ReadString(const std::string& prompt, std::string* value);
            static bool ReadInt(const std::string& prompt, int min_value, int max_value, int* value);
            static bool ReadBool(const std::string& prompt, bool* value);
            static void WriteLine(const std::string& text);
    };

}

#endif
