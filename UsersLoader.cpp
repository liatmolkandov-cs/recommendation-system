#include "UsersLoader.h"
#include "Movie.h"
#include "RecommendationSystem.h"
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>

std::vector<User> UsersLoader::create_users(const std::string& users_file_path, std::unique_ptr<RecommendationSystem> rs)
{
    std::ifstream file(users_file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("");
    }

    std::shared_ptr<RecommendationSystem> shared_rs = std::move(rs);
    std::vector<User> users;
    std::string line;

    if (!std::getline(file, line))
    {
        return users;
    }

    std::vector<sp_movie> movies_in_header;
    std::stringstream header_ss(line);
    std::string movie_full_name;
    while (header_ss >> movie_full_name)
    {
        size_t dash_pos = movie_full_name.find_last_of('-');
        std::string name = movie_full_name.substr(0, dash_pos);
        int year = std::stoi(movie_full_name.substr(dash_pos + 1));
        movies_in_header.push_back(shared_rs->get_movie(name, year));
    }

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string user_name;
        ss >> user_name;

        rank_map user_ranks(HASH_START, sp_movie_hash, sp_movie_equal);
        std::string rank_str;
        for (size_t i = 0; i < movies_in_header.size(); ++i)
        {
            if (!(ss >> rank_str)) break;
            if (rank_str != "NA")
            {
                double score = std::stod(rank_str);
                if (score < 1 || score > 10)
                {
                    throw std::invalid_argument("");
                }
                user_ranks[movies_in_header[i]] = score;
            }
        }
        users.emplace_back(user_name, user_ranks, shared_rs);
    }

    file.close();
    return users;
}