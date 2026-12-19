#pragma once
#include <iostream>
#include <string>
using namespace std;

class VideoGame
{
private:
    string title;
    string genre;
    double price;
    double rating;
    static int gameCount;

public:
    // Constructors
    VideoGame();
    VideoGame(string t, string g, double p, double r);
    // Destructor
    ~VideoGame();
    // Setters
    void setTitle(string t);
    void setGenre(string g);
    void setPrice(double p);
    void setRating(double r);
    // Getters
    string getTitle();
    string getGenre();
    double getPrice();
    double getRating();
    // Extra Requests
    void displayDetails();
    // Static Functions
    static int getGameCount();
};
