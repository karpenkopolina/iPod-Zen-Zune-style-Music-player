#include "Assignment 1.h"
#include "sortAndShuffle.h"
#include <stdio.h>
#include <string.h>
int main(void) {
   //declare variables
	Artist artists[MAX_ARTIST];
	char playlist[MAX_SONGS][MAX_LEN];
	int total_number_of_songs = 0; //total number of songs
	int artist_count = 0; //how many artists we have
	// call functions for details
	input_details(artists, playlist ,&artist_count, &total_number_of_songs);
	// sort artists & songs
	sortArtists(artists , artist_count);
	sortSongs(artists , artist_count);
	// print the sorted artists and songs
	printf("Sorted list of songs: \n");
	for (int i = 0; i < artist_count; i++) {
		printf("%s\n", artists[i].name);
		for (int j = 0; j < artists[i].number_of_songs; j++) {
			printf("- %s\n", artists[i].song[j]);
		}
	}
	shuffleSongs(playlist , total_number_of_songs);
	// print the shuffled playlist
	printf("Shuffled Playlist: \n");
	for (int i = 0; i < total_number_of_songs; i++){
		printf("%s\n", playlist[i]);
	}
	// print ASCII art (it shows House Stark of Winterfell's sigil from Game of Thrones because it's my favourite series )
	get_ASCII();
	return 0;
}
void input_details(Artist a[], char p[][MAX_LEN], int *num_of_artists, int *num_of_songs){
	// initialize index for playlist to 0
	int index = 0;
	for ( int i = 0; i < MAX_ARTIST; i++) {
		printf("Insert an artist/group name: ");
		fgets(a[i].name, MAX_LEN, stdin);
		if (i == 0){
			while (a[0].name[0] == '\n') {  // while the user keeps entering no artists - keep asking to enter at least one artist
				printf("Insert an least one artist/group name: ");
				fgets(a[0].name, MAX_LEN, stdin);
			}
		}
		else{
			if (a[i].name[0] == '\n'){  // if the name is empty - exit the loop for entering artists
				break;
			}
		}
		(*num_of_artists)++; //increase artist counter
		int len_name = strlen(a[i].name);
		if (len_name > 0 && a[i].name[len_name - 1] == '\n'){  // if artist is entered - remove the newline character
			a[i].name[len_name -1] = '\0';
		}
		a[i].number_of_songs = 0;  // set the personal song count to 0
			for (int j = 0; j < MAX_PERSONAL_SONG; j++) {
				printf("Insert song %d for %s : ", j + 1, a[i].name);
				fgets(a[i].song[j], MAX_LEN, stdin);
				if (j == 0){
					while (a[i].song[j][0] == '\n'){ // while the user keeps entering no songs - keep asking to enter at least one song
						printf("Insert at least one song %d for %s : ", j + 1, a[i].name);
						fgets(a[i].song[j], MAX_LEN, stdin);
					}
				}
				else{
					if (a[i].song[j][0]=='\n'){ // when user entered no song - exit the loop for entering songs for current artist
						break;
					}
				}
				a[i].number_of_songs++; // increase personal song count
				unsigned int len_song = strlen(a[i].song[j]);
				if (len_song > 0 && a[i].song[j][len_song - 1] == '\n'){ // if song is entered - remove the newline character
					a[i].song[j][len_song - 1] = '\0';
				}
				if (2 * index + 1 < MAX_SONGS){ // check the boundaries of an array playlist
					// copy the artist and a song into playlist
					strcpy(p[2*index], a[i].name);
					strcat(p[2*index], " - ");
					strcat(p[2*index], a[i].song[j]);
					// copy the artist and a song twice
					strcpy(p[2*index + 1], p[2*index]);
					index++; // increase the index for playlist
				    (*num_of_songs) += 2; // increment total number of songs
				}
				// if playlist is full - exit
				else{
					printf("Playlist is full\n");
					break;
				}
			}
	}
}
void get_ASCII(){
printf(
"\n"
"\n"
"\n"
"\n"
"\n"
"                                               @\n"
"                                                @@@@          @@@@\n"
"                                       @@         @::::::::::::::@@@@@@@@-\n"
"                                         @::::::::::@@@@@@@::::::::::::::@@@@@@#\n"
"                              @@       @@@#:::::@@@:::::::::@:::::::::::::::::@:@\n"
"                                -@@-:::::::+:::::::@@::@@::@:::::::@@@@@@@@@@@@::@@@@@@*\n"
"                                @@:@.:@@@:::::@:::::::-:+::@-@:*:@@:::@::::@=@:@@@:::::::+@@@.\n"
"                        @@@@:::::.@::::@::::::::@::-::@::::::::::::@::::@@:@#:::::::::@@@::::@::@=\n"
"                           @@@@@@@:::::::@@@@@@:::@:::::::::::@:::#::::@@:::::::::@@.:::::#:::@@#\n"
"                @@:+@@@@*::@::::@::::::@:::::@::::::@@@@@@@@@@:::::@@:::@@@@@@:::::::@#:::::@:@@\n"
"                  @@::::::@::::::@:::::@:::::::::::::::::::@@::::@::::@  @      @@:::::@:::::@\n"
"                  @@@@@@:@:::::@@::::::@:::::@:@@@@@@:::::::::::@:::@  @ @@   @@@   @@:::::@@\n"
"          =@+:::::::@::::@@@@@@@::::::@@@@@@#@:::::@::::::::::::::@@@       @  @@  @  @@  :\n"
"              @@::@@::::@:::::@:::::@@::::::@:::::::-::::::::::::@:-::@ @ @        *\n"
"           @@::@-@@@:::@::::::@:::::@:::::::@::::::@:@@@@@@::::::@::::::@  @  @       =\n"
"      @@::::::@:::::::@@::::-@::::::@::::::@:+@@@@@::::::@:::::::::::#@::::@    @@  @\n"
"         @@::@:::::::@@@@@@@@:::::::@:::@@@@:::::@:::::::@=:::::@::::::::@::::@@ @@  @\n"
"            @@@@@%@@@:::::::@:::::@@::::::@::::::@:::::::@:::-@@:::#@@@@-:::@::::@@@\n"
"             @::::::@::::::=@@@:::@:::::::#::::::@@@@@@@:@-:@::::@        @::::::::\n"
"             @:::::%@:::::@@::::::@::::::@:::::@@:::@::::::@@::@          @:::@::-@\n"
"            @@@*#  @::::::@:::::::@:::::@@:::::@::::@::::@@@::@          @   @-@@\n"
"                  @:::::::@::::::@@@@::@.::::::=::::@::@:::@:@               @\n"
"                  @::::::@@@@@@@@-:::::@:::::::%::::::@-:-@ @@\n"
"                  @@@@@@@@:::::@:::::::@::::::@@@@@@::@::@   +\n"
"                        @::::::@-::::::#@:@@@:::*@:::%@@@          @\n"
"                        @::::::@+:::*@@@@:::::::@-::@  @@          @ # - #   . = @   @%\n"
"                        @::::@@@@::::::@::::::::@-:@    @\n"
"                              *@:::::::@::::::@%:@:@       %  @       @  %    @   %   %  #  @  %\n"
"                              @*:::::::@@@@@:::@@@@         %  %      @   %%  %   %   %     @  %\n"
"                              =@::::@@@::::@::@@  @         *%  % %   %     % %   @   %     @ %\n"
"                                     @:::::@:@@    @         %@  %   *%      @%   %   %     @  %\n"
"                                    *@::::@@@@              @%%:   @%+  @%     % %% %    %%  @%%\n"
"                                     @:::@  @@            %      %    %   %    @  %  #@  + %\n"
"                                     @::@    @            %      %     @   %   %  % .  @ : %  %%@%\n"
"                                      @@.                  %   % %@   %    @#  %  @ %    %  %   %\n"
"                                       @\n"
"                                                                      -  # %% %\n"
"\n"
"\n"
"\n"
);}