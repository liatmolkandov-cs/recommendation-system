#ifndef USER_H
#define USER_H
#include <unordered_map>
#include <vector>
#include <string>
#include "Movie.h"

class RecommendationSystem;

typedef std::unordered_map<sp_movie, double, hash_func,equal_func> rank_map;

class User
{
public:
    User(const std::string& name, rank_map ranks, std::shared_ptr<RecommendationSystem> rs);
    const std::string& get_name() const;
    void add_movie_to_user(const std::string &name, int year,
                         const std::vector<double> &features,
                         double rate);
    const rank_map& get_ranks() const;
    sp_movie get_rs_recommendation_by_content();
    sp_movie get_rs_recommendation_by_cf(int k);
    double get_rs_prediction_score_for_movie(const std::string& name, int year, int k);
    friend std::ostream& operator<<(std::ostream& os, const User& user);

private:
    std::string _name;
    rank_map _ranks;
    std::shared_ptr<RecommendationSystem> _rs;
};

#endif //USER_H
