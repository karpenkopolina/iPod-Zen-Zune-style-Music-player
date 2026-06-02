#ifndef SORT_AND_SHUFFLE_H
#define SORT_AND_SHUFFLE_H
#include "Assignment 1.h"
#include <stdbool.h>
// define function prototypes
void sortArtists(Artist sortedArtists[], int numOfArtists);
void sortSongs(Artist songsOfAnArtist[], int numOfArtists);
void to_upperCase(char original_1[MAX_LEN], char original_2[MAX_LEN], char copy_1[MAX_LEN], char copy_2[MAX_LEN]);
void shuffleSongs(char songsToBeShuffled[][MAX_LEN], int numOfSongs);
void get_ASCII();
bool is_allowed_song(char songToBeShuffled[][MAX_LEN], int index, int random_index);

#endif
