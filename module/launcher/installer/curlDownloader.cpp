#include "launcher/installer/curlDownloader.hpp"
#include "launcher/report.hpp"

namespace by {

    BY(DEF_ME(curlDownloader))

    nbool me::getStr(const std::string& url, std::string& out) {
        curl::res got = _curl.downloadAsStr(url);
        WHEN(!got.has())
            .ret(report::fail("can't download %s: %s", url.c_str(), curl_easy_strerror(got.getErr())));
        out = *got;
        return true;
    }

    nbool me::getFile(const std::string& url, const std::string& path) {
        curl::res got = _curl.downloadAsFile(url, path);
        WHEN(!got.has())
            .ret(report::fail("can't download %s: %s", url.c_str(), curl_easy_strerror(got.getErr())));
        return true;
    }
}
