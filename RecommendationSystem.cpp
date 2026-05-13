#include "RecommendationSystem.h"
#include <cmath>
#include <numeric>
#include <algorithm>
#include <set>

RecommendationSystem::RecommendationSystem() : _movies_data() {}

sp_movie RecommendationSystem::add_movie_to_rs(const std::string& name, int year, const std::vector<double>& features) {
    for (double val : features) {
        if (val < 1 || val > 10) {
            throw std::invalid_argument("");
        }
    }
    sp_movie new_movie = std::make_shared<Movie>(name, year);
    _movies_data[new_movie] = features;
    return new_movie;
}

sp_movie RecommendationSystem::get_movie(const std::string& name, int year) const {
    sp_movie temp_movie = std::make_shared<Movie>(name, year);
    auto it = _movies_data.find(temp_movie);
    if (it != _movies_data.end()) {
        return it->first;
    }
    return nullptr;
}

double calculate_similarity(const std::vector<double>& v1, const std::vector<double>& v2) {
    double dot_product = 0, norm_v1 = 0, norm_v2 = 0;
    for (size_t i = 0; i < v1.size(); ++i) {
        dot_product += v1[i] * v2[i];
        norm_v1 += v1[i] * v1[i];
        norm_v2 += v2[i] * v2[i];
    }
    return dot_product / (std::sqrt(norm_v1) * std::sqrt(norm_v2));
}

sp_movie RecommendationSystem::recommend_by_content(const User& user) {
    auto user_ranks = user.get_ranks();
    double sum_ranks = 0;
    for (const auto& pair : user_ranks) {
        sum_ranks += pair.second;
    }
    double avg = sum_ranks / user_ranks.size();

    std::vector<double> preference_vector;
    bool first = true;

    for (const auto& pair : user_ranks) {
        double normalized_rank = pair.second - avg;
        const auto& features = _movies_data[pair.first];
        if (first) {
            preference_vector.resize(features.size(), 0.0);
            first = false;
        }
        for (size_t i = 0; i < features.size(); ++i) {
            preference_vector[i] += normalized_rank * features[i];
        }
    }

    sp_movie best_movie = nullptr;
    double max_similarity = -2.0;

    for (const auto& pair : _movies_data) {
        if (user_ranks.find(pair.first) == user_ranks.end()) {
            double sim = calculate_similarity(preference_vector, pair.second);
            if (sim > max_similarity) {
                max_similarity = sim;
                best_movie = pair.first;
            }
        }
    }
    return best_movie;
}

double RecommendationSystem::predict_movie_score(const User& user, const sp_movie& movie, int k) {
    auto user_ranks = user.get_ranks();
    const auto& target_features = _movies_data[movie];

    std::vector<std::pair<double, double>> similarities;
    for (const auto& pair : user_ranks) {
        double sim = calculate_similarity(target_features, _movies_data[pair.first]);
        similarities.push_back({sim, pair.second});
    }

    std::sort(similarities.begin(), similarities.end(), [](const auto& a, const auto& b) {
        return a.first > b.first;
    });

    double numerator = 0, denominator = 0;
    for (int i = 0; i < k; ++i) {
        numerator += similarities[i].first * similarities[i].second;
        denominator += similarities[i].first;
    }
    return numerator / denominator;
}

sp_movie RecommendationSystem::recommend_by_cf(const User& user, int k) {
    auto user_ranks = user.get_ranks();
    sp_movie best_movie = nullptr;
    double max_score = -1.0;

    for (const auto& pair : _movies_data) {
        if (user_ranks.find(pair.first) == user_ranks.end()) {
            double score = predict_movie_score(user, pair.first, k);
            if (score > max_score) {
                max_score = score;
                best_movie = pair.first;
            }
        }
    }
    return best_movie;
}

std::ostream& operator<<(std::ostream& os, const RecommendationSystem& rs) {
    for (const auto& pair : rs._movies_data) {
        os << *(pair.first);
    }
    return os;
}