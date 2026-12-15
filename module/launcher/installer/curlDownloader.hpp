/** @file */
#pragma once

#include "launcher/installer/curl.hpp"
#include "launcher/installer/downloadable.hpp"

namespace by {

    /** @ingroup launcher */
    class _nout curlDownloader: public downloadable {
        BY(ME(curlDownloader, downloadable))

    public:
        nbool getStr(const std::string& url, std::string& out) override;
        nbool getFile(const std::string& url, const std::string& path) override;

    private:
        curl _curl;
    };
}
