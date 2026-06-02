#ifndef ASSIGNMENT_1_H
#define ASSIGNMENT_1_H
#define MAX_ARTIST 4
#define MAX_PERSONAL_SONG 3
#define MAX_SONGS 24
#define MAX_LEN 80
// Define a new type called "Artist"
typedef struct Artist
{
    char name [MAX_LEN]; // name of a current artist
    char song[MAX_PERSONAL_SONG][MAX_LEN]; // songs of a current artist
    int number_of_songs ; // number of song each artist has
} Artist;
// Define function prototypes
void input_details(Artist a[], char p[][MAX_LEN], int *num_of_artists, int *num_of_songs); // function to get the artists and songs

#endif