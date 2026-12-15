#include "launcher/installer/curlDownloader.hpp"
#include "launcher/launcher.hpp"
#include "launcher/report.hpp"

#include <clog/logger.hpp>

#include <filesystem>

using namespace by;

int main(int argc, char* argv[]) {
    // clog is for developers; what a user needs is reported by the launcher itself.
    logger::get().setEnable(false);
    const std::string self = platformAPI::getExecPath();
    WHEN(self.empty()) .ret((report::fail("can't find where the launcher is."), 1));

    curlDownloader net;
    return launcher(std::filesystem::path(self).parent_path().string(), net).run(args(argv + 1, argv + argc));
}
