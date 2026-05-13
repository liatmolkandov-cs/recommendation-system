#include "RecommendationSystemLoader.h"
#include <fstream>
#include <sstream>

std::unique_ptr<RecommendationSystem> RecommendationSystemLoader::create_rs_from_movies(const std::string& movies_file_path)
{
    std::ifstream file(movies_file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("");
    }

    auto rs = std::make_unique<RecommendationSystem>();
    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string movie_info;
        ss >> movie_info;

        size_t dash_pos = movie_info.find_last_of('-');
        std::string name = movie_info.substr(0, dash_pos);
        int year = std::stoi(movie_info.substr(dash_pos + 1));

        std::vector<double> features;
        double feature_val;
        while (ss >> feature_val)
        {
            if (feature_val < 1 || feature_val > 10)
            {
                throw std::invalid_argument("");
            }
            features.push_back(feature_val);
        }
        rs->add_movie_to_rs(name, year, features);
    }

    file.close();
    return rs;
}
