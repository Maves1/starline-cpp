#include <iostream>
#include <string>

#include <cpr/cpr.h>
#include <openssl/evp.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace
{
    std::string md5(const std::string &toHash)
    {
        unsigned char hash[EVP_MAX_MD_SIZE];
        unsigned int length = 0;

        if (EVP_Digest(toHash.data(), toHash.size(), hash, &length,
                       EVP_md5(), nullptr) != 1)
        {
            throw std::runtime_error("MD5 calculation failed");
        }

        std::ostringstream result;
        result << std::hex << std::setfill('0');

        for (unsigned int i = 0; i < length; ++i)
            result << std::setw(2) << static_cast<int>(hash[i]);

        return result.str();
    }

    std::string sha1(const std::string &toHash)
    {
        unsigned char hash[EVP_MAX_MD_SIZE];
        unsigned int length = 0;

        if (EVP_Digest(toHash.data(), toHash.size(), hash, &length,
                       EVP_sha1(), nullptr) != 1)
        {
            throw std::runtime_error("sha1 calculation failed");
        }

        std::ostringstream result;
        result << std::hex << std::setfill('0');

        for (unsigned int i = 0; i < length; ++i)
            result << std::setw(2) << static_cast<int>(hash[i]);

        return result.str();
    }
}

namespace starlineapi
{
    std::string getAppCode(const std::string &appId, const std::string &appSecret)
    {
        const std::string url = "https://id.starline.ru/apiV3/application/getCode/";

        const std::string secret = ::md5(appSecret);
        const cpr::Parameters params{{"appId", appId}, {"secret", secret}};

        cpr::Response r = cpr::Get(cpr::Url{url}, params);
        const auto json = json::parse(r.text);

        if (json["state"].get<int>() == 1)
        {
            const std::string appCode = json["desc"]["code"].get<std::string>();
            return appCode;
        }

        return "";
    }

    std::string getAppToken(const std::string &appId, const std::string &appSecret,
                            const std::string &appCode)
    {
        const std::string url = "https://id.starline.ru/apiV3/application/getToken/";

        const cpr::Parameters params{{"appId", appId}, {"secret", ::md5(appSecret + appCode)}};
        const cpr::Response r = cpr::Get(cpr::Url{url}, params);

        const auto json = json::parse(r.text);
        if (json["state"].get<int>() == 1)
        {
            const std::string appToken = json["desc"]["token"].get<std::string>();
            return appToken;
        }

        return "";
    }

    std::string getSLIDUserToken(const std::string &appToken,
                                 const std::string &login,
                                 const std::string &password)
    {
        const std::string url = "https://id.starline.ru/apiV3/user/login/";

        const cpr::Parameters params{{"token", appToken}};
        const cpr::Payload payload{{"login", login}, {"pass", ::sha1(password)}};

        const cpr::Response r = cpr::Post(cpr::Url{url}, params, payload);
        const auto json = json::parse(r.text);
        if (json["state"].get<int>() == 1)
        {
            const std::string slidUserToken = json["desc"]["user_token"].get<std::string>();
            return slidUserToken;
        }

        return "";
    }

    std::string getSLNETToken(const std::string &slidToken)
    {
        const std::string url = "https://developer.starline.ru/json/v2/auth.slid";

        const json payload{{"slid_token", slidToken}};

        cpr::Response r = cpr::Post(cpr::Url{url}, cpr::Header{{"Content-Type", "application/json"}}, cpr::Body{payload.dump()});

        if (r.status_code != 200)
        {
            std::cerr << "status_code: " << r.status_code << "\n";
            return "";
        }

        const std::string slnetCookieName = "slnet";
        for (const cpr::Cookie &cookie : r.cookies)
        {
            if (cookie.GetName() == slnetCookieName)
            {
                return cookie.GetValue();
            }
        }

        std::cerr << "error: no slnet cookie\n";
        return "";
    }

    std::string auth(const std::string &appId, const std::string &appSecret,
                     const std::string &login, const std::string &password)
    {
        const std::string appCode = getAppCode(appId, appSecret);
        const std::string appToken = getAppToken(appId, appSecret, appCode);
        const std::string slidUserToken = getSLIDUserToken(appToken, login, password);
        const std::string slnetToken = getSLNETToken(slidUserToken);

        return appCode;
    }

}
