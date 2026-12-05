#include <iostream>
#include <string>

namespace starlineapi
{

    std::string getAppCode(const std::string &appId, const std::string &appSecret);

    std::string getAppToken(const std::string &appId, const std::string &appSecret,
                            const std::string &appCode);

    std::string getSLIDUserToken(const std::string &appToken,
                                 const std::string &login,
                                 const std::string &password);

    std::string getSLNETToken(const std::string &slidToken);

    std::string auth(const std::string &appId, const std::string &appSecret,
                     const std::string &login, const std::string &password);

}