#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H
#include <map>
#include "User.h"


typedef bool (*comparator_func)(const sp_movie& m1,const sp_movie& m2);
typedef std::map<sp_movie , std::vector<double>, comparator_func> movies_map;
bool sp_movie_comp(const sp_movie& m1,const sp_movie& m2);

class RecommendationSystem
{
 private:
  movies_map recommendation_system;
  double calculate_similarity(const std::vector<double>& vec1, const
  std::vector<double>& vec2) const;

public:

	explicit RecommendationSystem();

    /**
     * adds a new movie to the system
     * @param name name of movie
     * @param year year it was made
     * @param features features for movie
     * @return shared pointer for movie in system
     */
	sp_movie add_movie_to_rs(const std::string& name, int year,const
    std::vector<double>& features);


    /**
     * a function that calculates the movie with highest score based
     * on movie features
     * @param ranks user ranking to use for algorithm
     * @return shared pointer to movie in system
     */
	sp_movie recommend_by_content(const User& user);

    /**
     * a function that calculates the movie with highest predicted score
     * based on ranking of other movies
     * @param ranks user ranking to use for algorithm
     * @param k
     * @return shared pointer to movie in system
     */
	sp_movie recommend_by_cf(const User& user, int k);


    /**
     * Predict a user rating for a movie given argument using item cf
     * procedure with k most similar movies.
     * @param user_rankings: ranking to use
     * @param movie: movie to predict
     * @param k:
     * @return score based on algorithm as described in pdf
     */
	double predict_movie_score(const User &user, const sp_movie &movie,
												  int k);

	/**
	 * gets a shared pointer to movie in system
	 * @param name name of movie
	 * @param year year movie was made
	 * @return shared pointer to movie in system
	 */
	sp_movie get_movie(const std::string& name, int year) ;

  /**
   * output stream operator
   * @param os the output stream
   * @param rs the recommendation_system
   * @return output stream
   */
    friend std::ostream& operator<< (std::ostream &os, const
    RecommendationSystem &rs);
};


#endif //RECOMMENDATIONSYSTEM_H
