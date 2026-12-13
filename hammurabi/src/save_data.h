#ifndef HAMMURABI_SRC_SAVE_DATA_H_
#define HAMMURABI_SRC_SAVE_DATA_H_

#include <map>
#include <string>
#include <vector>

namespace hammurabi
{

    class SaveData
    {
        std::map<std::string, std::map<std::string, std::string>> sections_;

         public:
            void SetString(const std::string& section, const std::string& key, const std::string& value);
            void SetInt(const std::string& section, const std::string& key, int value);
            void SetDouble(const std::string& section, const std::string& key, double value);
            void SetBool(const std::string& section, const std::string& key, bool value);

            bool GetString(const std::string& section, const std::string& key, std::string* value) const;
            bool GetInt(const std::string& section, const std::string& key, int* value) const;
            bool GetDouble(const std::string& section, const std::string& key, double* value) const;
            bool GetBool(const std::string& section, const std::string& key, bool* value) const;

            bool ReadFromFile(const std::string& file_name, std::string* error);
            bool WriteToFile(const std::string& file_name, std::string* error) const;
    };

    class ISaveable {
        public:
            virtual ~ISaveable() = default;
            virtual void Save(SaveData* data) const = 0;
            virtual void Load(const SaveData& data) = 0;
    };

    bool SaveGame(const std::vector<ISaveable*>& modules, std::string* error);
    bool LoadGame(const std::vector<ISaveable*>& modules, std::string* error);
    bool SaveFileExists();

}

#endif
