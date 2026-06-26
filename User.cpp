#include "User.h"
#include "RecommendationSystem.h"
#include <utility>

User::User (std::string   user_name, rank_map   ranks,
            std::shared_ptr<RecommendationSystem> rs):
            _user_name(std::move(user_name)), _ranks(std::move(ranks)),
            _recommendation_system(std::move(rs)){}

std::string User::get_name () const
{
  return _user_name;
}

void User::add_movie_to_user (const std::string &name, int year, const
std::vector<double> &features, double rate)
{
  sp_movie movie = _recommendation_system->add_movie_to_rs(name, year,
                                                           features);
  _ranks[movie] = rate;
}

const std::unordered_map<sp_movie, double, hash_func, equal_func> &
User::get_ranks () const
{
  return _ranks;
}

sp_movie User::get_rs_recommendation_by_content () const
{
  User temp_user(_user_name, _ranks, _recommendation_system);
  return _recommendation_system->recommend_by_content (temp_user);
}

sp_movie User::get_rs_recommendation_by_cf (int k) const
{
  User temp_user(_user_name, _ranks, _recommendation_system);
  return _recommendation_system->recommend_by_cf (temp_user, k);
}

double User::get_rs_prediction_score_for_movie (const std::string &name, int
year, int k) const
{
  sp_movie movie = std::make_shared<Movie>(name, year);
  User temp_user(_user_name, _ranks, _recommendation_system);
  return _recommendation_system->predict_movie_score (temp_user, movie, k);
}

std::ostream &operator<< (std::ostream &os, const User &user)
{
  os << "name:" << user._user_name << std::endl;
  os << *(user._recommendation_system);
  os << std::endl;
  return os;
}

