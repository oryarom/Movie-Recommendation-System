# Movie Recommendation System (C++)

A C++ implementation of a movie recommendation system developed as part of a university C++ Programming course.

The system recommends movies using two common recommendation approaches:

- **Content-Based Filtering** – recommends movies based on a user's preferences and movie feature vectors.
- **Collaborative Filtering (Item-Based)** – predicts user ratings based on the similarity between movies.

## Features

- Object-oriented design with multiple interacting classes
- Movie database management
- User rating management
- Content-based recommendation algorithm
- Item-based collaborative filtering recommendation
- Movie score prediction
- File loading for movies and users
- Cosine similarity calculation
- Smart pointer (`std::shared_ptr`, `std::unique_ptr`) usage
- STL containers (`std::map`, `std::unordered_map`, `std::vector`)

## Project Structure

```
Movie
├── Movie
├── User
├── RecommendationSystem
├── RecommendationSystemLoader
└── UsersLoader
```

### Main Components

- **Movie** – Represents a movie with its name and release year.
- **User** – Stores user ratings and requests recommendations.
- **RecommendationSystem** – Implements the recommendation algorithms.
- **RecommendationSystemLoader** – Loads movie information and feature vectors.
- **UsersLoader** – Loads users and their ratings from input files.

## Algorithms

### Content-Based Recommendation

The system builds a user preference vector by:

1. Computing the user's average rating.
2. Normalizing ratings.
3. Weighting movie feature vectors by normalized ratings.
4. Recommending the unseen movie with the highest cosine similarity to the preference vector.

### Collaborative Filtering

For an unrated movie, the system:

1. Computes cosine similarity between the target movie and movies rated by the user.
2. Selects the **k** most similar movies.
3. Predicts a rating using a weighted average of similarities.

## Technologies

- C++
- Object-Oriented Programming
- STL
- Smart Pointers
- File Parsing
- Cosine Similarity

## Learning Outcomes

This project provided hands-on experience with:

- Object-oriented software design
- Modular C++ development
- Smart pointer memory management
- STL containers and algorithms
- Recommendation algorithms
- Software architecture across multiple source files
