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
    // getExecPath() gives utf-8, but the launcher passes paths around as narrow strings that windows
    // reads in its ansi code page, as streams and fopen() do: u8path() then string() converts between them.
    const std::string home = std::filesystem::u8path(self).parent_path().string();
    return launcher(home, net).run(args(argv + 1, argv + argc));
}
