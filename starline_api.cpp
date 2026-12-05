#include <iostream>
#include <string>

namespace starlineapi
{
    std::string getAppCode(const std::string &appId, const std::string &appSecret)
    {
        const std::string url = "https://id.starline.ru/apiV3/application/getCode/";

        std::string appCode;

        return appCode;
    }

    std::string getAppToken(const std::string &appId, const std::string &appSecret,
                            const std::string &appCode)
    {
        std::string appToken;

        return appToken;
    }

    std::string getSLIDUserToken(const std::string &appToken,
                                 const std::string &login,
                                 const std::string &password)
    {
        std::string slidUserToken;

        return slidUserToken;
    }

    std::string getSLNETToken(const std::string &slidToken)
    {
        std::string slnetToken;

        return slnetToken;
    }

    std::string auth(const std::string &appId, const std::string &appSecret,
                     const std::string &login, const std::string &password)
    {
        const std::string appCode = getAppCode(appId, appSecret);
        const std::string appToken = getAppToken(appId, appSecret, appCode);
        const std::string slidUserToken = getSLIDUserToken(appToken, login, password);
        const std::string slnetToken = getSLNETToken(slidUserToken);

        return slnetToken;
    }

}
