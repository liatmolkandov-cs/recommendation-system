#ifndef USERFACTORY_H
#define USERFACTORY_H

#include <vector>
#include <string>
#include <memory>
#include "User.h"

class UsersLoader
{
public:
    UsersLoader() = delete;

    static std::vector<User> create_users(const std::string& users_file_path, std::unique_ptr<RecommendationSystem> rs);
};

#endif //USERFACTORY_H