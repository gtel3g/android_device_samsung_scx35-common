#include "KeyDisabler.h"

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/strings.h>
#include <unistd.h>

namespace vendor {
namespace lineage {
namespace touch {
namespace V1_0 {
namespace implementation {

static constexpr char kControlPath[] = "/sys/class/input/nav_keys_disabled";

Return<bool> KeyDisabler::isEnabled() {
    std::string value;
    if (!android::base::ReadFileToString(kControlPath, &value)) {
        LOG(ERROR) << "Failed to read " << kControlPath;
        return false;
    }
    return android::base::Trim(value) == "1";
}

Return<bool> KeyDisabler::setEnabled(bool enabled) {
    if (access(kControlPath, F_OK) != 0 ||
        !android::base::WriteStringToFile(enabled ? "1" : "0", kControlPath)) {
        LOG(ERROR) << "Failed to write " << kControlPath;
        return false;
    }
    return true;
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace touch
}  // namespace lineage
}  // namespace vendor
