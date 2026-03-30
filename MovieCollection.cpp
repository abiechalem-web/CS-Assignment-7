#include "MovieCollection.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

MovieCollection::MovieCollection() {
    root = nullptr;
}

void _destructMovieCollection(Movie *movie) {
    if (movie == nullptr) return;
    _destructMovieCollection(movie->left);
    _destructMovieCollection(movie->right);
    delete movie;
}

MovieCollection::~MovieCollection() {
    _destructMovieCollection(root);
    root = nullptr;
}

void MovieCollection::removeMovie(string movieName) {
    Movie* parent = nullptr;
    Movie* curr = root;

    // 1. Find the node to delete
    while (curr != nullptr && curr->movieName != movieName) {
        parent = curr;
        if (movieName < curr->movieName) curr = curr->left;
        else curr = curr->right;
    }

    if (curr == nullptr) {
        cout << "Movie not found!" << endl;
        return;
    }

    // 2. Handle Two Children Case
    if (curr->left != nullptr && curr->right != nullptr) {
        Movie* succParent = curr;
        Movie* succ = curr->right;

        while (succ->left != nullptr) {
            succParent = succ;
            succ = succ->left;
        }

        // Copy successor data to current node
        curr->movieName = succ->movieName;
        curr->genre = succ->genre;
        curr->director = succ->director;

        // Shift pointers so we delete the successor instead
        parent = succParent;
        curr = succ;
    }

    // 3. Handle Zero or One Child Case
    Movie* child = (curr->left != nullptr) ? curr->left : curr->right;

    if (parent == nullptr) {
        root = child;
    } else if (parent->left == curr) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    delete curr;
}

void MovieCollection::rotateLeftCollection(string movieName) {
    Movie* parent = nullptr;
    Movie* x = root;

    while (x != nullptr && x->movieName != movieName) {
        parent = x;
        if (movieName < x->movieName) x = x->left;
        else x = x->right;
    }

    // Cannot rotate left if node doesn't exist or has no right child
    if (x == nullptr || x->right == nullptr) {
        return;
    }

    Movie* y = x->right;
    x->right = y->left;
    y->left = x;

    if (parent == nullptr) {
        root = y;
    } else if (parent->left == x) {
        parent->left = y;
    } else {
        parent->right = y;
    }
}

string MovieCollection::closestParent(string movie1, string movie2) {
    // Helper to check existence
    auto find = [&](string name) {
        Movie* temp = root;
        while(temp) {
            if(temp->movieName == name) return true;
            temp = (name < temp->movieName) ? temp->left : temp->right;
        }
        return false;
    };

    if (!find(movie1) || !find(movie2)) {
        cout << "Movie not found!" << endl;
        return "Error - wrong movie name";
    }

    Movie* curr = root;
    while (curr != nullptr) {
        if (movie1 < curr->movieName && movie2 < curr->movieName) {
            curr = curr->left;
        } else if (movie1 > curr->movieName && movie2 > curr->movieName) {
            curr = curr->right;
        } else {
            // Found the split point
            return curr->movieName;
        }
    }
    return "Error - wrong movie name";
}
