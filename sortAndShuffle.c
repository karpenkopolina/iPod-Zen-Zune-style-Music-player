#include <stdio.h>
#include <string.h>
#include "Assignment 1.h"
#include "sortAndShuffle.h"
#include <stdlib.h>
#include <time.h>
#define MAX_LEN 80
/*
* This method sorts the artists alphabetically. It takes as input:
* - sortedArtists: the struct of artists that that should be sorted
* - numOfArtists: the total number of artists
*
*/
void sortArtists(Artist sortedArtists[] , int numOfArtists){
    Artist swap; // declare the swap
    // declare arrays for copies to check the correct alphabetical order
    char artist_copy_1[MAX_LEN];
    char artist_copy_2[MAX_LEN];
    for (int i = 1; i < numOfArtists; i++){
        int j = i;
        // copy current names into arrays and convert them to uppercase letters
        to_upperCase(sortedArtists[j].name, sortedArtists[j - 1].name, artist_copy_1, artist_copy_2);
        // place the current artist copy 1 in a correct position in the right-hand side of an array
        while (j > 0 && (strcmp(artist_copy_1, artist_copy_2) < 0)){
            swap = sortedArtists[j];
            sortedArtists[j] = sortedArtists[j - 1];
            sortedArtists[j - 1] = swap;
            j--;
            //check every next iteration
            to_upperCase(sortedArtists[j].name, sortedArtists[j - 1].name, artist_copy_1, artist_copy_2);
        }
    }
}
/*
* This method sorts the songs of a specific artist alphabetically. It takes as input:
* - songsOfAnArtist: the struct of an artist with songs
* - numOfArtists: the number of artists provided from the standard input
*/
void sortSongs(Artist songsOfAnArtist[], int numOfArtists){
    char swap[MAX_LEN]; // declare the swap
    // declare arrays for copies to check the correct alphabetical order
    char song_copy_1[MAX_LEN];
    char song_copy_2[MAX_LEN];
    for (int a = 0; a < numOfArtists; a++){
        for (int i = 1; i < songsOfAnArtist[a].number_of_songs; i++){
            int j = i;
            // copy current songs into arrays and convert them to uppercase letters
            to_upperCase(songsOfAnArtist[a].song[j], songsOfAnArtist[a].song[j - 1], song_copy_1, song_copy_2);
            // place the current song 1 in a correct position in the right-hand side of an array
            while (j > 0 && (strcmp(song_copy_1, song_copy_2) < 0)){
                strcpy(swap, songsOfAnArtist[a].song[j]);
                strcpy(songsOfAnArtist[a].song[j], songsOfAnArtist[a].song[j - 1]);
                strcpy(songsOfAnArtist[a].song[j - 1], swap);
                j--;
                //check every next iteration
                to_upperCase(songsOfAnArtist[a].song[j], songsOfAnArtist[a].song[j - 1], song_copy_1, song_copy_2);
            }
        }
    }
}
/*
* This method shuffles a set of songs. It takes as input:
* - songsToBeShuffled: the array of the songs that should be shuffled
* - numOfSongs: the number of songs to be shuffled
* - the algorithm goes from left to right starting from index = 0 choosing
* - from current index
*/
void shuffleSongs(char songsToBeShuffled[][80], int numOfSongs){
    // declare variables
    int index = 0, rand_index, attemps, U = numOfSongs / 2;
    char temp[MAX_LEN];
    srand(time(NULL));
    // we need at least 6 unique songs to shuffle with repetition after 5 different songs
    if (U < 6)
        printf("Warning: Only %d unique songs were provided. The “repeat after 5 different songs” rule requires at least 6 unique songs, so the playlist was generated without this constraint.\n", numOfSongs / 2);
    while (index < numOfSongs - 1){
        // initialize attempts to 0 every time we are finding the song for swapping
        attemps = 0;
        bool found = false;
        while (attemps < 15){
            rand_index = index + 1 + rand() % (numOfSongs - index - 1); // generate the random index in a range i + 1 to number of songs
            // if the random song does not appear in previous i - 5 positions then swap
            if (is_allowed_song(songsToBeShuffled, index, rand_index)){
                strcpy(temp, songsToBeShuffled[index]);
                strcpy(songsToBeShuffled[index], songsToBeShuffled[rand_index]);
                strcpy(songsToBeShuffled[rand_index], temp);
                // if we found the song to swap with, move to next song and exit the loop for attemps
                found = true;
                index++;
                break;
            }
            // every time condition is not satisfied increase attemps
            attemps++;
        }
        // if we just don't have the song that doesn't appear in prev 5 positions - find the random song to avoid infinite loop
        if (!found ){
            rand_index = index + 1 + rand() % (numOfSongs - index - 1);
            strcpy(temp, songsToBeShuffled[index]);
            strcpy(songsToBeShuffled[index], songsToBeShuffled[rand_index]);
            strcpy(songsToBeShuffled[rand_index], temp);
            index++;
        }
    }
}
void to_upperCase(char original_1[MAX_LEN], char original_2[MAX_LEN], char copy_1[MAX_LEN], char copy_2[MAX_LEN]){
    //since ctype.h is not allowed for this assignment subtract from lowercase 32
    int i,j;
    for (i = 0; original_1[i] != '\0' ; i++){
        if (original_1[i] >= 'a' && original_1[i] <= 'z'){
            copy_1[i] = original_1[i] - 32;
        }
        else{
            copy_1[i] = original_1[i];
        }
    }
    copy_1[i] = '\0';
    for (j = 0; original_2[j] != '\0' ; j++){
        if (original_2[j] >= 'a' && original_2[j] <= 'z'){
            copy_2[j] = original_2[j] - 32;
        }
        else{
            copy_2[j] = original_2[j];
        }
    }
    copy_2[j] = '\0';
}
 bool is_allowed_song(char songToBeShuffled[][MAX_LEN], int index, int random_index){
    // if we are swapping for the first time, we have nothing to compare with
    if (index == 0){
      return true;
    }
    // if the random song appears in i - 1, i - 2.... i - 5 positions - it is not allowed to swap
    for (int i = index - 1; i >= index - 5 && i >= 0 ; i--){
        if (strcmp(songToBeShuffled[i], songToBeShuffled[random_index]) == 0){
            return false;
        }
    }
    return true;
}