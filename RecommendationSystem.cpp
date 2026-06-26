#include <numeric>
#include <valarray>
#include "RecommendationSystem.h"


RecommendationSystem::RecommendationSystem ():
recommendation_system(sp_movie_comp){}

sp_movie RecommendationSystem::add_movie_to_rs (const std::string &name, int
year, const std::vector<double> &features)
{
  Movie new_movie(name, year);
  sp_movie movie = std::make_shared<Movie>(new_movie);
  recommendation_system[movie] = features;
  return movie;
}

/**
 * This function builds the preference vector based on user ratings and
 * recommendation system.
 * @param user_ratings A map containing user ratings
 * @param recommendation_system A map of the recommendation system
 * @return The user's preference vector.
 */
std::vector<double> build_preference_vec(const rank_map& user_ratings,
                                         const movies_map&
                                         recommendation_system)
{
  std::vector<double> preference_vec;
  double sum = 0;
  int num_of_movies = 0;
  for(const auto& item : user_ratings)
  {
    if (item.second > 0)
    {
      sum += item.second;
      num_of_movies++;
    }
  }
  double average = sum / num_of_movies;
  size_t feature_size = recommendation_system.begin()->second.size();
  preference_vec.assign (feature_size, 0.0);
  for (const auto& item : user_ratings)
  {
    if (item.second > 0)
    {
      double adjusted_rating = item.second - average;
      const std::vector<double>& features =
          recommendation_system.at (item.first);
      for (size_t i = 0; i < feature_size; ++i)
      {
        preference_vec[i] += adjusted_rating * features[i];
      }
    }
  }
  return preference_vec;
}

sp_movie RecommendationSystem::recommend_by_content (const User &user)
{
  std::vector<double> preference_vec =
      build_preference_vec (user.get_ranks(), recommendation_system);
  sp_movie best_movie = nullptr;
  double best_similarity = -1.0;
  for (const auto& entry: recommendation_system)
  {
    const auto& movie = entry.first;
    if (user.get_ranks().find (movie) == user.get_ranks().end())
    {
      const std::vector<double>& features = entry.second;
      double similarity = calculate_similarity (preference_vec,
                                                features);
      if (similarity > best_similarity)
      {
        best_similarity = similarity;
        best_movie = movie;
      }
    }
  }
  return best_movie;
}

sp_movie RecommendationSystem::recommend_by_cf (const User &user, int k)
{
  sp_movie best_movie = nullptr;
  double best_score = -1;
  for (const auto& entry : recommendation_system)
  {
    const sp_movie movie = entry.first;
    if (user.get_ranks().find (movie) == user.get_ranks().end())
    {
      double predict_score = predict_movie_score (user, movie, k);
      if (predict_score > best_score)
      {
        best_score = predict_score;
        best_movie = movie;
      }
    }
  }
  return best_movie;
}

double RecommendationSystem::predict_movie_score (const User &user, const
sp_movie &movie, int k)
{
  std::vector<std::pair<double, double>> similarities;
  for (const auto& user_ranting : user.get_ranks())
  {
    const sp_movie& rated_movie = user_ranting.first;
    double rating = user_ranting.second;
    const std::vector<double>& rated_movie_feature = recommendation_system
        .at (rated_movie);
    const std::vector<double>& target_movie_feature = recommendation_system
        .at (movie);
    double similarity = calculate_similarity (rated_movie_feature,
                                              target_movie_feature);
    if (similarity > 0)
    {
      similarities.emplace_back (similarity, rating);
    }
  }
  std::sort (similarities.begin(), similarities.end(),
             std::greater<>());
  int count = std::min (k, static_cast<int>(similarities.size()));
  double weighted_sum = 0.0;
  double sum_of_weights = 0.0;
  for (int i = 0; i < count; ++i)
  {
    weighted_sum += similarities[i].first * similarities[i].second;
    sum_of_weights += similarities[i].first;
  }
  if (sum_of_weights == 0)
  {
    return 0.0;
  }
  return weighted_sum / sum_of_weights;
}

sp_movie RecommendationSystem::get_movie (const std::string &name, int year)

{
  Movie temp_movie(name, year);
  sp_movie temp_movie_ptr = std::make_shared<Movie>(temp_movie);
  auto key = recommendation_system.lower_bound(temp_movie_ptr);
  if(key != recommendation_system.end() && (*key->first).get_name() == name
  && (*key->first).get_year() == year)
  {
    return key->first;
  }
  return nullptr;
}

std::ostream & operator<< (std::ostream &os, const RecommendationSystem& rs)
{
  for (const auto& entry : rs.recommendation_system)
  {
      os << *(entry.first);
  }
  return os;
}

/**
 * This function calculates the cosine similarity between two vectors
 * @param vec1 First vector
 * @param vec2 Second vector
 * @return The cosine similarity between vec1 and vec2. Returns 0.0 if
 * either vectors has zero magnitude.
 */
double RecommendationSystem::calculate_similarity (const std::vector<double>
    &vec1, const std::vector<double> &vec2) const
{
  double dot_product = std::inner_product(vec1.begin(),
                                          vec1.end(),
                                          vec2.begin(), 0.0);
  double magnitude1 = std::sqrt(std::inner_product(vec1.begin(),
                                                   vec1.end(),
                                                   vec1.begin(),
                                                   0.0));
  double magnitude2 = std::sqrt(std::inner_product(vec2.begin(),
                                                   vec2.end(),
                                                  vec2.begin(),
                                                  0.0));
  if (magnitude1 == 0 || magnitude2 == 0)
  {
    return 0.0;
  }
  return dot_product / (magnitude1 * magnitude2);
}

/**
 * comparison function used for an map
 * @param m1 First movie
 * @param m2 Second movie
 * @return true if m1 is less than m2, comparing by year and name, else false
 */
bool sp_movie_comp(const sp_movie& m1,const sp_movie& m2)
{
  return *m1 < *m2;
}

