#ifndef HAMMURABI_SRC_CONSOLE_IO_H_
#define HAMMURABI_SRC_CONSOLE_IO_H_

#include <string>

namespace hammurabi {

class ConsoleIo {
 public:
    static bool ReadString(const std::string& prompt, std::string* value);
  bool ReadInt(const std::string& prompt, int min_value, int max_value,
               int* value) const;
  bool ReadBool(const std::string& prompt, bool* value) const;
  static void WriteLine(const std::string& text);

 private:
  static void Write(const std::string& text);
};

}  // namespace hammurabi

#endif  // HAMMURABI_SRC_CONSOLE_IO_H_
