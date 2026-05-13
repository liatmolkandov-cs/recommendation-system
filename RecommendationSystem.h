#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include "User.h"
#include "Movie.h"
#include <map>
#include <vector>

struct MoviePtrComparator {
    bool operator()(const sp_movie& lhs, const sp_movie& rhs) const {
        return *lhs < *rhs;
    }
};

class RecommendationSystem
{
public:
    RecommendationSystem();
    sp_movie add_movie_to_rs(const std::string& name, int year, const std::vector<double>& features);
    sp_movie recommend_by_content(const User& user);
    sp_movie recommend_by_cf(const User& user, int k);
    double predict_movie_score(const User& user, const sp_movie& movie, int k);
    sp_movie get_movie(const std::string& name, int year) const;
    friend std::ostream& operator<<(std::ostream& os, const RecommendationSystem& rs);

private:
    std::map<sp_movie, std::vector<double>, MoviePtrComparator> _movies_data;
};

#endif // RECOMMENDATIONSYSTEM_H