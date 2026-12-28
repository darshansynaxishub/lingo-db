#include "lingodb/utility/Setting.h"
#include <algorithm>
#include <mutex>
#include <unordered_map>

namespace utility = lingodb::utility;

template <>
std::optional<std::string> utility::parseSetting<std::string>(const std::string& value) {
   return value;
}
template <>
std::optional<bool> utility::parseSetting<bool>(const std::string& value) {
   std::string mutValue = value;
   std::transform(mutValue.begin(), mutValue.end(), mutValue.begin(), ::tolower);
   if (mutValue == "true") {
      return true;
   } else if (mutValue == "false") {
      return false;
   } else {
      try {
         size_t charactersParsed;
         int res = std::stoi(value, &charactersParsed);
         if (charactersParsed != value.size()) {
            return std::nullopt;
         }
         return res;
      } catch (std::invalid_argument& e) {
         return std::nullopt;
      }
   }
}
struct RegisteredSettings {
   std::mutex mutex;
   std::unordered_map<std::string, utility::Setting*> settings;
};
namespace {
RegisteredSettings& getRegisteredSettings() {
   static RegisteredSettings settings;
   return settings;
}
} // namespace

void utility::Setting::registerSetting() {
   auto& settings = getRegisteredSettings();
   std::lock_guard<std::mutex> lock(settings.mutex);
   if (settings.settings.find(key) != settings.settings.end()) {
      throw std::runtime_error("Setting with key " + key + " already exists");
   }
   settings.settings[key] = this;
}

void utility::Setting::unregisterSetting() {
   auto& settings = getRegisteredSettings();
   std::lock_guard<std::mutex> lock(settings.mutex);
   settings.settings.erase(key);
}
void utility::Setting::error(std::string message) {
   throw std::runtime_error(message);
}
