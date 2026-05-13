#include "User.h"
#include "RecommendationSystem.h"

User::User(const std::string& name, rank_map ranks, std::shared_ptr<RecommendationSystem> rs)
    : _name(name), _ranks(ranks), _rs(rs) {}

const std::string& User::get_name() const {
    return _name;
}

void User::add_movie_to_user(const std::string &name, int year,
                             const std::vector<double> &features,
                             double rate) {
    sp_movie movie = _rs->add_movie_to_rs(name, year, features);
    _ranks[movie] = rate;
}

const rank_map& User::get_ranks() const {
    return _ranks;
}

sp_movie User::get_rs_recommendation_by_content() {
    return _rs->recommend_by_content(*this);
}

sp_movie User::get_rs_recommendation_by_cf(int k) {
    return _rs->recommend_by_cf(*this, k);
}

double User::get_rs_prediction_score_for_movie(const std::string& name, int year, int k) {
    sp_movie movie = _rs->get_movie(name, year);
    return _rs->predict_movie_score(*this, movie, k);
}

std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "name: " << user._name << "\n" << *(user._rs) << std::endl;
    return os;
}