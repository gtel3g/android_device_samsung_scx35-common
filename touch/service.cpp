#define LOG_TAG "vendor.lineage.touch@1.0-service.scx35"

#include <android-base/logging.h>
#include <hidl/HidlTransportSupport.h>

#include "KeyDisabler.h"

using ::android::OK;
using ::android::sp;
using ::vendor::lineage::touch::V1_0::IKeyDisabler;
using ::vendor::lineage::touch::V1_0::implementation::KeyDisabler;

int main() {
    android::hardware::configureRpcThreadpool(1, true);

    sp<IKeyDisabler> service = new KeyDisabler();
    if (service->registerAsService() != OK) {
        LOG(ERROR) << "Cannot register KeyDisabler service";
        return 1;
    }

    android::hardware::joinRpcThreadpool();
    return 1;
}
