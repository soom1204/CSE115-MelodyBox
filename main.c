/* MelodyBox- Music Library and Playlist Manager
CSE115L: Programming Language I lab, Section 11, Group 5
Submitted To: Syed Tamim
Team Members:
Soomaiya Chowdhury
Md Samiun Mahmud
Sazzad Hossain Himel
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 100
#define MAX_NAME 50
#define MAX_LINE 1024
#define MAX_PLAYLIST_SONGS 100
#define INITIAL_CAPACITY 10
#define INITIAL_PLAYLIST_CAPACITY 5
#define SONGS_FILE "songs.txt"
#define PLAYLISTS_FILE "playlists.txt"
#define HISTORY_FILE "history.txt"
#define NO_ALBUM "-"
#define MATCH_ALL 0
#define MATCH_TITLE 1
#define MATCH_ARTIST 2
#define MATCH_GENRE 3
#define MATCH_ALBUM 4
#define MATCH_ONE_ARTIST 5

struct Song
{
    int id;
    char title[MAX_TEXT];
    char artist[MAX_TEXT];
    char album[MAX_TEXT];
    char genre[MAX_NAME];
    int duration;
    int year;
    int plays;
    float rating;
};

struct Playlist
{
    char name[MAX_NAME];
    int songIds[MAX_PLAYLIST_SONGS];
    int count;
};

struct Album
{
    char name[MAX_TEXT];
    char artist[MAX_TEXT];
    int songCount;
    int totalTime;
    int year;
};

struct Artist
{
    char name[MAX_TEXT];
    int songCount;
    int albumCount;
    int plays;
};

struct Song *library;
int songCount;
int songCapacity;
int nextSongId;

struct Playlist *playlists;
int playlistCount;
int playlistCapacity;

void initLibrary(void);
void initPlaylists(void);
int growLibrary(struct Song **list, int *capacity);
int growPlaylists(struct Playlist **list, int *capacity);
void loadSongs(void);
void saveSongs(void);
void loadPlaylists(void);
void savePlaylists(void);
void freeAll(void);

void addSong(void);
void editSong(void);
void deleteSong(void);
void readSongFields(struct Song *s, int ignoreIndex);
void viewAllSongs(void);
void printSongHeader(void);
void printSongRow(struct Song s);
int findSongIndexById(int id);
struct Song *getSongById(int id);
int isDuplicateSong(char title[], char artist[], int ignoreIndex);
int pickSongByName(int playlistIndex);

void createPlaylist(void);
void viewPlaylists(void);
void showPlaylist(int index);
void addSongToPlaylist(void);
void removeSongFromPlaylist(void);
void deletePlaylist(void);
int selectPlaylist(void);
int findPlaylistByName(char name[]);
int playlistDuration(struct Playlist p);
int playlistPosition(int index, int id);
void removeSongFromAllPlaylists(int songId);

void playSong(void);
void logPlay(struct Song *s);
int countHistory(void);
void viewHistory(void);

int songMatches(struct Song s, int mode, char key[]);
int printMatchingSongs(int mode, char key[]);
struct Album *makeAlbumList(int mode, char key[], int *count);
int findAlbum(struct Album list[], int count, char name[]);
void sortAlbums(struct Album list[], int count);
void printAlbumTable(struct Album list[], int count);
void chooseAlbum(struct Album list[], int count, int mode, char key[]);
void showAlbum(struct Album a, int mode, char key[]);
void albumToPlaylist(struct Album a, int mode, char key[]);
void viewAllAlbums(void);
struct Artist *makeArtistList(int *count);
int countArtistAlbums(char artist[]);
void viewAllArtists(void);
void showArtist(struct Artist a);

void searchSongs(int mode);
void searchByArtist(char key[]);
void searchAlbums(char key[]);
void sortSongs(void);
int shouldSwap(struct Song a, struct Song b, int mode);
void swapSongs(struct Song *a, struct Song *b);

void readLine(char buf[], int size);
int getInt(int min, int max);
float getFloat(float min, float max);
void readText(char prompt[], char buf[], int size, int allowBlank);
int readDuration(void);
int confirm(char message[]);
void toLowerStr(char s[]);
int containsIgnoreCase(char text[], char key[]);
int compareIgnoreCase(char a[], char b[]);
void formatDuration(int seconds, char out[]);
char *plural(int n);
void pauseScreen(void);

void libraryMenu(void);
void playlistMenu(void);
void searchMenu(void);

int main(void)
{
    int choice;

    initLibrary();
    initPlaylists();
    loadSongs();
    loadPlaylists();

    do
    {
        printf("\n+------------------------------------------------+\n");
        printf("|               M E L O D Y B O X                |\n");
        printf("+------------------------------------------------+\n");
        printf("  1. Song library\n");
        printf("  2. Playlists\n");
        printf("  3. Play a song\n");
        printf("  4. Search\n");
        printf("  5. Sort library\n");
        printf("  6. Play history\n");
        printf("  0. Save and exit\n");
        printf("Enter your choice: ");
        choice = getInt(0, 6);

        switch (choice)
        {
            case 1:
                libraryMenu();
                break;
            case 2:
                playlistMenu();
                break;
            case 3:
                playSong();
                pauseScreen();
                break;
            case 4:
                searchMenu();
                break;
            case 5:
                sortSongs();
                pauseScreen();
                break;
            case 6:
                viewHistory();
                pauseScreen();
                break;
        }
    }
    while (choice != 0);

    saveSongs();
    savePlaylists();
    freeAll();
    printf("Data saved. Goodbye!\n");

    return 0;
}

void initLibrary(void)
{
    songCount = 0;
    songCapacity = INITIAL_CAPACITY;
    nextSongId = 1;
    library = malloc(songCapacity * sizeof(struct Song));

    if (library == NULL)
    {
        printf("Error: not enough memory.\n");
        exit(1);
    }
}

void initPlaylists(void)
{
    playlistCount = 0;
    playlistCapacity = INITIAL_PLAYLIST_CAPACITY;
    playlists = malloc(playlistCapacity * sizeof(struct Playlist));

    if (playlists == NULL)
    {
        printf("Error: not enough memory.\n");
        freeAll();
        exit(1);
    }
}

int growLibrary(struct Song **list, int *capacity)
{
    struct Song *temp;
    int newCapacity = *capacity * 2;

    temp = realloc(*list, newCapacity * sizeof(struct Song));

    if (temp == NULL)
    {
        printf("Error: not enough memory to add more songs.\n");
        return 0;
    }

    *list = temp;
    *capacity = newCapacity;

    return 1;
}

int growPlaylists(struct Playlist **list, int *capacity)
{
    struct Playlist *temp;
    int newCapacity = *capacity * 2;

    temp = realloc(*list, newCapacity * sizeof(struct Playlist));

    if (temp == NULL)
    {
        printf("Error: not enough memory to add more playlists.\n");
        return 0;
    }

    *list = temp;
    *capacity = newCapacity;

    return 1;
}

void loadSongs(void)
{
    FILE *fp;
    char line[MAX_LINE];
    char *field[10];
    char extra;
    struct Song s;
    int count;
    int ok;
    int maxId = 0;
    int badLines = 0;

    fp = fopen(SONGS_FILE, "r");

    if (fp == NULL)
    {
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        count = 0;
        field[0] = strtok(line, "|");

        while (field[count] != NULL && count < 9)
        {
            count++;
            field[count] = strtok(NULL, "|");
        }

        if (count == 0)
        {
            continue;
        }

        ok = (count == 9 && field[9] == NULL);
        ok = ok && sscanf(field[0], "%d %c", &s.id, &extra) == 1 && s.id > 0;
        ok = ok && strlen(field[1]) < MAX_TEXT && strlen(field[2]) < MAX_TEXT;
        ok = ok && strlen(field[3]) < MAX_TEXT && strlen(field[4]) < MAX_NAME;
        ok = ok && sscanf(field[5], "%d %c", &s.duration, &extra) == 1;
        ok = ok && s.duration >= 1 && s.duration <= 120 * 60;
        ok = ok && sscanf(field[6], "%d %c", &s.year, &extra) == 1;
        ok = ok && s.year >= 1900 && s.year <= 2100;
        ok = ok && sscanf(field[7], "%d %c", &s.plays, &extra) == 1 && s.plays >= 0;
        ok = ok && sscanf(field[8], "%f %c", &s.rating, &extra) == 1;
        ok = ok && s.rating >= 0.0f && s.rating <= 5.0f;

        if (!ok)
        {
            badLines++;
            continue;
        }

        if (songCount == songCapacity && !growLibrary(&library, &songCapacity))
        {
            break;
        }

        strcpy(s.title, field[1]);
        strcpy(s.artist, field[2]);
        strcpy(s.album, field[3]);
        strcpy(s.genre, field[4]);
        library[songCount] = s;
        songCount++;

        if (s.id > maxId)
        {
            maxId = s.id;
        }
    }

    fclose(fp);
    nextSongId = maxId + 1;

    if (badLines > 0)
    {
        printf("Warning: %d bad line(s) in %s were skipped.\n", badLines, SONGS_FILE);
    }
}

void saveSongs(void)
{
    FILE *fp;
    int i;

    fp = fopen(SONGS_FILE, "w");

    if (fp == NULL)
    {
        printf("Error: could not save %s.\n", SONGS_FILE);
        return;
    }

    for (i = 0; i < songCount; i++)
    {
        fprintf(fp, "%d|%s|%s|%s|%s|", library[i].id, library[i].title, library[i].artist, library[i].album, library[i].genre);
        fprintf(fp, "%d|%d|%d|%.1f\n", library[i].duration, library[i].year, library[i].plays, library[i].rating);
    }

    fclose(fp);
}

void loadPlaylists(void)
{
    FILE *fp;
    char line[MAX_LINE];
    char *field[4];
    char *token;
    char extra;
    struct Playlist p;
    int count;
    int listed;
    int id;
    int ok;
    int badLines = 0;

    fp = fopen(PLAYLISTS_FILE, "r");

    if (fp == NULL)
    {
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        count = 0;
        field[0] = strtok(line, "|");

        while (field[count] != NULL && count < 3)
        {
            count++;
            field[count] = strtok(NULL, "|");
        }

        if (count == 0)
        {
            continue;
        }

        ok = (count == 2 || (count == 3 && field[3] == NULL));
        ok = ok && strlen(field[0]) < MAX_NAME;
        ok = ok && sscanf(field[1], "%d %c", &listed, &extra) == 1;
        ok = ok && listed >= 0 && listed <= MAX_PLAYLIST_SONGS;
        p.count = 0;
        token = NULL;

        if (ok && count == 3)
        {
            token = strtok(field[2], ",");
        }

        while (token != NULL && ok)
        {
            ok = sscanf(token, "%d %c", &id, &extra) == 1 && p.count < MAX_PLAYLIST_SONGS;

            if (ok && findSongIndexById(id) != -1)
            {
                p.songIds[p.count] = id;
                p.count++;
            }

            token = strtok(NULL, ",");
        }

        if (!ok)
        {
            badLines++;
            continue;
        }

        if (playlistCount == playlistCapacity && !growPlaylists(&playlists, &playlistCapacity))
        {
            break;
        }

        strcpy(p.name, field[0]);
        playlists[playlistCount] = p;
        playlistCount++;
    }

    fclose(fp);

    if (badLines > 0)
    {
        printf("Warning: %d bad line(s) in %s were skipped.\n", badLines, PLAYLISTS_FILE);
    }
}

void savePlaylists(void)
{
    FILE *fp;
    int i;
    int j;

    fp = fopen(PLAYLISTS_FILE, "w");

    if (fp == NULL)
    {
        printf("Error: could not save %s.\n", PLAYLISTS_FILE);
        return;
    }

    for (i = 0; i < playlistCount; i++)
    {
        fprintf(fp, "%s|%d|", playlists[i].name, playlists[i].count);

        for (j = 0; j < playlists[i].count; j++)
        {
            if (j > 0)
            {
                fprintf(fp, ",");
            }

            fprintf(fp, "%d", playlists[i].songIds[j]);
        }

        fprintf(fp, "\n");
    }

    fclose(fp);
}

void freeAll(void)
{
    free(library);
    library = NULL;
    free(playlists);
    playlists = NULL;
}

void addSong(void)
{
    struct Song s;

    if (songCount == songCapacity && !growLibrary(&library, &songCapacity))
    {
        return;
    }

    readSongFields(&s, -1);
    s.id = nextSongId;
    s.plays = 0;
    nextSongId++;

    library[songCount] = s;
    songCount++;
    saveSongs();
    printf("Song added successfully. ID = %d\n", s.id);
}

void editSong(void)
{
    struct Song s;
    int index;

    if (songCount == 0)
    {
        printf("The library is empty.\n");
        return;
    }

    index = pickSongByName(-1);

    if (index == -1)
    {
        return;
    }

    printSongRow(library[index]);
    s = library[index];
    readSongFields(&s, index);

    library[index] = s;
    saveSongs();
    printf("Song updated.\n");
}

void deleteSong(void)
{
    char message[MAX_TEXT + 20];
    int index;
    int id;
    int i;

    if (songCount == 0)
    {
        printf("The library is empty.\n");
        return;
    }

    index = pickSongByName(-1);

    if (index == -1)
    {
        return;
    }

    id = library[index].id;
    sprintf(message, "Delete %s? (y/n): ", library[index].title);

    if (!confirm(message))
    {
        printf("Delete cancelled.\n");
        return;
    }

    removeSongFromAllPlaylists(id);

    for (i = index; i < songCount - 1; i++)
    {
        library[i] = library[i + 1];
    }

    songCount--;
    saveSongs();
    savePlaylists();
    printf("Song deleted.\n");
}

void readSongFields(struct Song *s, int ignoreIndex)
{
    readText("Enter song title: ", s->title, MAX_TEXT, 0);
    readText("Enter artist: ", s->artist, MAX_TEXT, 0);

    while (isDuplicateSong(s->title, s->artist, ignoreIndex))
    {
        printf("This song is already in the library. Enter a different title or artist.\n");
        readText("Enter song title: ", s->title, MAX_TEXT, 0);
        readText("Enter artist: ", s->artist, MAX_TEXT, 0);
    }

    readText("Enter album (blank for none): ", s->album, MAX_TEXT, 1);
    readText("Enter genre: ", s->genre, MAX_NAME, 0);

    printf("Enter duration (mm:ss): ");
    s->duration = readDuration();

    printf("Enter release year: ");
    s->year = getInt(1900, 2100);

    printf("Enter rating (0.0 - 5.0): ");
    s->rating = getFloat(0.0f, 5.0f);
}

void viewAllSongs(void)
{
    int i;

    if (songCount == 0)
    {
        printf("The library is empty. Add a song first.\n");
        return;
    }

    printSongHeader();

    for (i = 0; i < songCount; i++)
    {
        printSongRow(library[i]);
    }
}

void printSongHeader(void)
{
    printf("%-4s%-24s%-18s%-22s%-12s%-7s%-7s%s\n", "ID", "Title", "Artist", "Album", "Genre", "Time", "Plays", "Rating");
}

void printSongRow(struct Song s)
{
    char timeText[16];

    formatDuration(s.duration, timeText);
    printf("%-4d%-24.22s%-18.16s%-22.20s%-12.10s%-7s%-7d%.1f\n", s.id, s.title, s.artist, s.album, s.genre, timeText, s.plays, s.rating);
}

int findSongIndexById(int id)
{
    int i;

    for (i = 0; i < songCount; i++)
    {
        if (library[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

struct Song *getSongById(int id)
{
    int index = findSongIndexById(id);

    if (index == -1)
    {
        return NULL;
    }

    return &library[index];
}

int isDuplicateSong(char title[], char artist[], int ignoreIndex)
{
    int i;

    for (i = 0; i < songCount; i++)
    {
        if (i != ignoreIndex && compareIgnoreCase(library[i].title, title) == 0 && compareIgnoreCase(library[i].artist, artist) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int pickSongByName(int playlistIndex)
{
    char key[MAX_TEXT];
    int *matches;
    int found = 0;
    int choice;
    int songIndex;
    int i;

    if (songCount == 0)
    {
        printf("The library is empty.\n");
        return -1;
    }

    readText("Enter song name (or part of it): ", key, MAX_TEXT, 0);

    matches = malloc(songCount * sizeof(int));

    if (matches == NULL)
    {
        printf("Error: not enough memory.\n");
        return -1;
    }

    for (i = 0; i < songCount; i++)
    {
        if (containsIgnoreCase(library[i].title, key) && (playlistIndex == -1 || playlistPosition(playlistIndex, library[i].id) != -1))
        {
            matches[found] = i;
            found++;
        }
    }

    if (found == 0)
    {
        if (playlistIndex == -1)
        {
            printf("No songs found.\n");
        }
        else
        {
            printf("That song is not in this playlist.\n");
        }

        free(matches);
        return -1;
    }

    if (found == 1)
    {
        songIndex = matches[0];
    }
    else
    {
        printf("%-5s%-30s%-22s%s\n", "No.", "Title", "Artist", "Album");

        for (i = 0; i < found; i++)
        {
            printf("%-5d%-30.28s%-22.20s%.30s\n", i + 1, library[matches[i]].title, library[matches[i]].artist, library[matches[i]].album);
        }

        printf("Choose a song (0 to cancel): ");
        choice = getInt(0, found);

        if (choice == 0)
        {
            printf("Cancelled.\n");
            free(matches);
            return -1;
        }

        songIndex = matches[choice - 1];
    }

    free(matches);

    return songIndex;
}

void createPlaylist(void)
{
    char name[MAX_NAME];

    readText("Enter playlist name: ", name, MAX_NAME, 0);

    if (findPlaylistByName(name) != -1)
    {
        printf("A playlist with that name already exists.\n");
        return;
    }

    if (playlistCount == playlistCapacity && !growPlaylists(&playlists, &playlistCapacity))
    {
        return;
    }

    strcpy(playlists[playlistCount].name, name);
    playlists[playlistCount].count = 0;
    playlistCount++;
    savePlaylists();
    printf("Playlist created.\n");
}

void viewPlaylists(void)
{
    char timeText[16];
    int i;

    if (playlistCount == 0)
    {
        printf("There are no playlists yet.\n");
        return;
    }

    printf("%-5s%-30s%-8s%s\n", "No.", "Name", "Songs", "Total time");

    for (i = 0; i < playlistCount; i++)
    {
        formatDuration(playlistDuration(playlists[i]), timeText);
        printf("%-5d%-30.28s%-8d%s\n", i + 1, playlists[i].name, playlists[i].count, timeText);
    }
}

void showPlaylist(int index)
{
    char timeText[16];
    int songIndex;
    int i;

    printf("\nPlaylist: %s\n", playlists[index].name);

    if (playlists[index].count == 0)
    {
        printf("This playlist is empty.\n");
        return;
    }

    printSongHeader();

    for (i = 0; i < playlists[index].count; i++)
    {
        songIndex = findSongIndexById(playlists[index].songIds[i]);

        if (songIndex != -1)
        {
            printSongRow(library[songIndex]);
        }
    }

    formatDuration(playlistDuration(playlists[index]), timeText);
    printf("Total time: %s\n", timeText);
}

void addSongToPlaylist(void)
{
    int index;
    int songIndex;
    int id;

    index = selectPlaylist();

    if (index == -1)
    {
        return;
    }

    if (playlists[index].count == MAX_PLAYLIST_SONGS)
    {
        printf("This playlist is full.\n");
        return;
    }

    songIndex = pickSongByName(-1);

    if (songIndex == -1)
    {
        return;
    }

    id = library[songIndex].id;

    if (playlistPosition(index, id) != -1)
    {
        printf("That song is already in this playlist.\n");
        return;
    }

    playlists[index].songIds[playlists[index].count] = id;
    playlists[index].count++;
    savePlaylists();
    printf("Song added to %s.\n", playlists[index].name);
}

void removeSongFromPlaylist(void)
{
    int index;
    int songIndex;
    int position;
    int i;

    index = selectPlaylist();

    if (index == -1)
    {
        return;
    }

    if (playlists[index].count == 0)
    {
        printf("This playlist is empty.\n");
        return;
    }

    songIndex = pickSongByName(index);

    if (songIndex == -1)
    {
        return;
    }

    position = playlistPosition(index, library[songIndex].id);

    for (i = position; i < playlists[index].count - 1; i++)
    {
        playlists[index].songIds[i] = playlists[index].songIds[i + 1];
    }

    playlists[index].count--;
    savePlaylists();
    printf("Song removed from %s.\n", playlists[index].name);
}

void deletePlaylist(void)
{
    char message[MAX_NAME + 20];
    int index;
    int i;

    index = selectPlaylist();

    if (index == -1)
    {
        return;
    }

    sprintf(message, "Delete %s? (y/n): ", playlists[index].name);

    if (!confirm(message))
    {
        printf("Delete cancelled.\n");
        return;
    }

    for (i = index; i < playlistCount - 1; i++)
    {
        playlists[i] = playlists[i + 1];
    }

    playlistCount--;
    savePlaylists();
    printf("Playlist deleted.\n");
}

int selectPlaylist(void)
{
    int i;

    if (playlistCount == 0)
    {
        printf("There are no playlists yet.\n");
        return -1;
    }

    for (i = 0; i < playlistCount; i++)
    {
        printf("  %d. %s\n", i + 1, playlists[i].name);
    }

    printf("Choose a playlist (0 to cancel): ");

    return getInt(0, playlistCount) - 1;
}

int findPlaylistByName(char name[])
{
    int i;

    for (i = 0; i < playlistCount; i++)
    {
        if (compareIgnoreCase(playlists[i].name, name) == 0)
        {
            return i;
        }
    }

    return -1;
}

int playlistDuration(struct Playlist p)
{
    int *idPtr = p.songIds;
    struct Song *song;
    int total = 0;
    int i;

    for (i = 0; i < p.count; i++)
    {
        song = getSongById(*(idPtr + i));

        if (song != NULL)
        {
            total = total + song->duration;
        }
    }

    return total;
}

int playlistPosition(int index, int id)
{
    int i;

    for (i = 0; i < playlists[index].count; i++)
    {
        if (playlists[index].songIds[i] == id)
        {
            return i;
        }
    }

    return -1;
}

void removeSongFromAllPlaylists(int songId)
{
    int p;
    int i;
    int j;

    for (p = 0; p < playlistCount; p++)
    {
        for (i = 0; i < playlists[p].count; i++)
        {
            if (playlists[p].songIds[i] == songId)
            {
                for (j = i; j < playlists[p].count - 1; j++)
                {
                    playlists[p].songIds[j] = playlists[p].songIds[j + 1];
                }

                playlists[p].count--;
                break;
            }
        }
    }
}

void playSong(void)
{
    char timeText[16];
    struct Song *song;
    int index;

    if (songCount == 0)
    {
        printf("The library is empty.\n");
        return;
    }

    index = pickSongByName(-1);

    if (index == -1)
    {
        return;
    }

    song = &library[index];

    formatDuration(song->duration, timeText);
    printf("Now playing: %s - %s (%s)\n", song->title, song->artist, timeText);

    song->plays++;
    logPlay(song);
    saveSongs();
}

void logPlay(struct Song *s)
{
    FILE *fp;

    fp = fopen(HISTORY_FILE, "a");

    if (fp == NULL)
    {
        printf("Could not save play history.\n");
        return;
    }

    fprintf(fp, "%d|", s->id);
    fputs(s->title, fp);
    fputc('|', fp);
    fputs(s->artist, fp);
    fputc('\n', fp);
    fclose(fp);
}

int countHistory(void)
{
    FILE *fp;
    int ch;
    int lines = 0;

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL)
    {
        return 0;
    }

    ch = fgetc(fp);

    while (!feof(fp))
    {
        if (ch == '\n')
        {
            lines++;
        }

        ch = fgetc(fp);
    }

    fclose(fp);

    return lines;
}

void viewHistory(void)
{
    FILE *fp;
    char title[MAX_TEXT];
    char artist[MAX_TEXT];
    int id;
    int number = 0;
    int total = countHistory();

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL || total == 0)
    {
        printf("No songs played yet.\n");

        if (fp != NULL)
        {
            fclose(fp);
        }

        return;
    }

    printf("\n--- Play history (%d plays, oldest first) ---\n", total);

    while (fscanf(fp, " %d|%99[^|]|%99[^\n]", &id, title, artist) == 3)
    {
        number++;
        printf("%3d. %s - %s (id %d)\n", number, title, artist, id);
    }

    fclose(fp);
}

int songMatches(struct Song s, int mode, char key[])
{
    if (mode == MATCH_TITLE)
    {
        return containsIgnoreCase(s.title, key);
    }

    if (mode == MATCH_ARTIST)
    {
        return containsIgnoreCase(s.artist, key);
    }

    if (mode == MATCH_GENRE)
    {
        return containsIgnoreCase(s.genre, key);
    }

    if (mode == MATCH_ALBUM)
    {
        return strcmp(s.album, NO_ALBUM) != 0 && containsIgnoreCase(s.album, key);
    }

    if (mode == MATCH_ONE_ARTIST)
    {
        return compareIgnoreCase(s.artist, key) == 0;
    }

    return 1;
}

int printMatchingSongs(int mode, char key[])
{
    int found = 0;
    int i;

    for (i = 0; i < songCount; i++)
    {
        if (songMatches(library[i], mode, key))
        {
            if (found == 0)
            {
                printSongHeader();
            }

            printSongRow(library[i]);
            found++;
        }
    }

    return found;
}

struct Album *makeAlbumList(int mode, char key[], int *count)
{
    struct Album *list;
    struct Album *a;
    int index;
    int i;

    *count = 0;
    list = malloc(songCount * sizeof(struct Album));

    if (list == NULL)
    {
        printf("Error: not enough memory.\n");
        return NULL;
    }

    for (i = 0; i < songCount; i++)
    {
        if (strcmp(library[i].album, NO_ALBUM) == 0 || !songMatches(library[i], mode, key))
        {
            continue;
        }

        index = findAlbum(list, *count, library[i].album);

        if (index == -1)
        {
            index = *count;
            strcpy(list[index].name, library[i].album);
            strcpy(list[index].artist, library[i].artist);
            list[index].songCount = 0;
            list[index].totalTime = 0;
            list[index].year = 0;
            (*count)++;
        }

        a = &list[index];

        if (compareIgnoreCase(a->artist, library[i].artist) != 0)
        {
            strcpy(a->artist, "Various artists");
        }

        a->songCount++;
        a->totalTime = a->totalTime + library[i].duration;

        if (library[i].year > a->year)
        {
            a->year = library[i].year;
        }
    }

    sortAlbums(list, *count);

    return list;
}

int findAlbum(struct Album list[], int count, char name[])
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (compareIgnoreCase(list[i].name, name) == 0)
        {
            return i;
        }
    }

    return -1;
}

void sortAlbums(struct Album list[], int count)
{
    struct Album temp;
    int i;
    int j;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (compareIgnoreCase(list[j].name, list[j + 1].name) > 0)
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

void printAlbumTable(struct Album list[], int count)
{
    char timeText[16];
    int i;

    printf("%-5s%-30s%-20s%-7s%-8s%s\n", "No.", "Album", "Artist", "Songs", "Time", "Year");

    for (i = 0; i < count; i++)
    {
        formatDuration(list[i].totalTime, timeText);
        printf("%-5d%-30.28s%-20.18s%-7d%-8s%d\n", i + 1, list[i].name, list[i].artist, list[i].songCount, timeText, list[i].year);
    }
}

void chooseAlbum(struct Album list[], int count, int mode, char key[])
{
    int choice;

    printAlbumTable(list, count);
    printf("Enter an album number to see its songs (0 to go back): ");
    choice = getInt(0, count);

    if (choice != 0)
    {
        showAlbum(list[choice - 1], mode, key);
    }
}

void showAlbum(struct Album a, int mode, char key[])
{
    char timeText[16];
    int i;

    formatDuration(a.totalTime, timeText);
    printf("\nAlbum:    %s\n", a.name);
    printf("Artist:   %s\n", a.artist);
    printf("Released: %d\n", a.year);
    printf("%d song%s, total time %s\n\n", a.songCount, plural(a.songCount), timeText);
    printf("%-5s%-34s%-20s%s\n", "ID", "Title", "Artist", "Time");

    for (i = 0; i < songCount; i++)
    {
        if (compareIgnoreCase(library[i].album, a.name) == 0 && songMatches(library[i], mode, key))
        {
            formatDuration(library[i].duration, timeText);
            printf("%-5d%-34.32s%-20.18s%s\n", library[i].id, library[i].title, library[i].artist, timeText);
        }
    }

    printf("\n  1. Make a playlist from this album   0. Back\n");
    printf("Enter your choice: ");

    if (getInt(0, 1) == 1)
    {
        albumToPlaylist(a, mode, key);
    }
}

void albumToPlaylist(struct Album a, int mode, char key[])
{
    char name[MAX_NAME];
    struct Playlist *p;
    int i;

    readText("Enter playlist name: ", name, MAX_NAME, 0);

    if (findPlaylistByName(name) != -1)
    {
        printf("A playlist with that name already exists.\n");
        return;
    }

    if (playlistCount == playlistCapacity && !growPlaylists(&playlists, &playlistCapacity))
    {
        return;
    }

    p = &playlists[playlistCount];
    strcpy(p->name, name);
    p->count = 0;

    for (i = 0; i < songCount && p->count < MAX_PLAYLIST_SONGS; i++)
    {
        if (compareIgnoreCase(library[i].album, a.name) == 0 && songMatches(library[i], mode, key))
        {
            p->songIds[p->count] = library[i].id;
            p->count++;
        }
    }

    playlistCount++;
    savePlaylists();
    printf("Playlist %s created with %d song%s.\n", p->name, p->count, plural(p->count));

    if (p->count < a.songCount)
    {
        printf("A playlist holds at most %d songs, so only the first %d were added.\n", MAX_PLAYLIST_SONGS, MAX_PLAYLIST_SONGS);
    }
}

void viewAllAlbums(void)
{
    struct Album *albums;
    int count;

    if (songCount == 0)
    {
        printf("The library is empty. Add a song first.\n");
        return;
    }

    albums = makeAlbumList(MATCH_ALL, "", &count);

    if (albums == NULL)
    {
        return;
    }

    if (count == 0)
    {
        printf("No albums yet. Songs with no album are not listed here.\n");
    }
    else
    {
        printf("--- All albums (%d) ---\n", count);
        chooseAlbum(albums, count, MATCH_ALL, "");
    }

    free(albums);
}

struct Artist *makeArtistList(int *count)
{
    struct Artist *list;
    struct Artist temp;
    int index;
    int i;
    int j;

    *count = 0;
    list = malloc(songCount * sizeof(struct Artist));

    if (list == NULL)
    {
        printf("Error: not enough memory.\n");
        return NULL;
    }

    for (i = 0; i < songCount; i++)
    {
        index = -1;

        for (j = 0; j < *count; j++)
        {
            if (compareIgnoreCase(list[j].name, library[i].artist) == 0)
            {
                index = j;
                break;
            }
        }

        if (index == -1)
        {
            index = *count;
            strcpy(list[index].name, library[i].artist);
            list[index].songCount = 0;
            list[index].plays = 0;
            list[index].albumCount = countArtistAlbums(library[i].artist);
            (*count)++;
        }

        list[index].songCount++;
        list[index].plays = list[index].plays + library[i].plays;
    }

    for (i = 0; i < *count - 1; i++)
    {
        for (j = 0; j < *count - i - 1; j++)
        {
            if (compareIgnoreCase(list[j].name, list[j + 1].name) > 0)
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    return list;
}

int countArtistAlbums(char artist[])
{
    int albums = 0;
    int seenBefore;
    int i;
    int j;

    for (i = 0; i < songCount; i++)
    {
        if (compareIgnoreCase(library[i].artist, artist) != 0 || strcmp(library[i].album, NO_ALBUM) == 0)
        {
            continue;
        }

        seenBefore = 0;

        for (j = 0; j < i; j++)
        {
            if (compareIgnoreCase(library[j].artist, artist) == 0 && compareIgnoreCase(library[j].album, library[i].album) == 0)
            {
                seenBefore = 1;
                break;
            }
        }

        if (!seenBefore)
        {
            albums++;
        }
    }

    return albums;
}

void viewAllArtists(void)
{
    struct Artist *artists;
    int count;
    int choice;
    int i;

    if (songCount == 0)
    {
        printf("The library is empty. Add a song first.\n");
        return;
    }

    artists = makeArtistList(&count);

    if (artists == NULL)
    {
        return;
    }

    printf("--- All artists (%d) ---\n", count);
    printf("%-5s%-32s%-7s%-8s%s\n", "No.", "Artist", "Songs", "Albums", "Plays");

    for (i = 0; i < count; i++)
    {
        printf("%-5d%-32.30s%-7d%-8d%d\n", i + 1, artists[i].name, artists[i].songCount, artists[i].albumCount, artists[i].plays);
    }

    printf("Enter an artist number to see their songs and albums (0 to go back): ");
    choice = getInt(0, count);

    if (choice != 0)
    {
        showArtist(artists[choice - 1]);
    }

    free(artists);
}

void showArtist(struct Artist a)
{
    struct Album *albums;
    int count;

    printf("\nArtist: %s\n", a.name);
    printf("Songs: %d   Albums: %d   Plays: %d\n\n", a.songCount, a.albumCount, a.plays);
    printMatchingSongs(MATCH_ONE_ARTIST, a.name);

    if (a.albumCount == 0)
    {
        printf("\nThis artist has no albums.\n");
        return;
    }

    albums = makeAlbumList(MATCH_ONE_ARTIST, a.name, &count);

    if (albums == NULL)
    {
        return;
    }

    printf("\nAlbums:\n");
    chooseAlbum(albums, count, MATCH_ONE_ARTIST, a.name);
    free(albums);
}

void searchSongs(int mode)
{
    char key[MAX_TEXT];

    if (songCount == 0)
    {
        printf("The library is empty.\n");
        return;
    }

    readText("Enter search keyword: ", key, MAX_TEXT, 0);

    if (mode == MATCH_ARTIST)
    {
        searchByArtist(key);
    }
    else if (mode == MATCH_ALBUM)
    {
        searchAlbums(key);
    }
    else if (printMatchingSongs(mode, key) == 0)
    {
        printf("No songs found.\n");
    }
}

void searchByArtist(char key[])
{
    struct Album *albums;
    int songsFound = 0;
    int albumCount;
    int choice;
    int i;

    for (i = 0; i < songCount; i++)
    {
        if (songMatches(library[i], MATCH_ARTIST, key))
        {
            songsFound++;
        }
    }

    if (songsFound == 0)
    {
        printf("No songs found.\n");
        return;
    }

    albums = makeAlbumList(MATCH_ARTIST, key, &albumCount);

    if (albums == NULL)
    {
        return;
    }

    printf("Found %d song%s on %d album%s.\n", songsFound, plural(songsFound), albumCount, plural(albumCount));

    if (albumCount == 0)
    {
        printMatchingSongs(MATCH_ARTIST, key);
    }
    else
    {
        printf("  1. Show songs   2. Show albums   0. Back\n");
        printf("Enter your choice: ");
        choice = getInt(0, 2);

        if (choice == 1)
        {
            printMatchingSongs(MATCH_ARTIST, key);
        }
        else if (choice == 2)
        {
            chooseAlbum(albums, albumCount, MATCH_ARTIST, key);
        }
    }

    free(albums);
}

void searchAlbums(char key[])
{
    struct Album *albums;
    int count;

    albums = makeAlbumList(MATCH_ALBUM, key, &count);

    if (albums == NULL)
    {
        return;
    }

    if (count == 0)
    {
        printf("No albums found.\n");
    }
    else
    {
        printf("Found %d album%s.\n", count, plural(count));
        chooseAlbum(albums, count, MATCH_ALBUM, key);
    }

    free(albums);
}

void sortSongs(void)
{
    int mode;
    int i;
    int j;

    if (songCount < 2)
    {
        printf("Add at least 2 songs before sorting.\n");
        return;
    }

    printf("Sort by: 1. Title  2. Artist  3. Duration  4. Plays  5. Rating  6. Year\n");
    printf("Enter your choice: ");
    mode = getInt(1, 6);

    for (i = 0; i < songCount - 1; i++)
    {
        for (j = 0; j < songCount - i - 1; j++)
        {
            if (shouldSwap(library[j], library[j + 1], mode))
            {
                swapSongs(&library[j], &library[j + 1]);
            }
        }
    }

    viewAllSongs();
}

int shouldSwap(struct Song a, struct Song b, int mode)
{
    if (mode == 1)
    {
        return compareIgnoreCase(a.title, b.title) > 0;
    }

    if (mode == 2)
    {
        return compareIgnoreCase(a.artist, b.artist) > 0;
    }

    if (mode == 3)
    {
        return a.duration > b.duration;
    }

    if (mode == 4)
    {
        return a.plays < b.plays;
    }

    if (mode == 5)
    {
        return a.rating < b.rating;
    }

    return a.year < b.year;
}

void swapSongs(struct Song *a, struct Song *b)
{
    struct Song temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

void readLine(char buf[], int size)
{
    int c;

    if (fgets(buf, size, stdin) == NULL)
    {
        printf("\nInput closed. Saving and exiting.\n");
        saveSongs();
        savePlaylists();
        freeAll();
        exit(0);
    }

    if (strchr(buf, '\n') == NULL)
    {
        c = getchar();

        while (c != '\n' && c != EOF)
        {
            c = getchar();
        }
    }

    buf[strcspn(buf, "\n")] = '\0';
}

int getInt(int min, int max)
{
    char line[MAX_LINE];
    int value;
    char extra;

    while (1)
    {
        readLine(line, sizeof(line));

        if (sscanf(line, "%d %c", &value, &extra) == 1 && value >= min && value <= max)
        {
            return value;
        }

        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

float getFloat(float min, float max)
{
    char line[MAX_LINE];
    float value;
    char extra;

    while (1)
    {
        readLine(line, sizeof(line));

        if (sscanf(line, "%f %c", &value, &extra) == 1 && value >= min && value <= max)
        {
            return value;
        }

        printf("Invalid input. Enter a number from %.1f to %.1f.\n", min, max);
    }
}

void readText(char prompt[], char buf[], int size, int allowBlank)
{
    char first;

    while (1)
    {
        printf("%s", prompt);
        readLine(buf, size);

        if (strchr(buf, '|') != NULL)
        {
            printf("The | character is not allowed. Try again.\n");
        }
        else if (sscanf(buf, " %c", &first) == 1)
        {
            return;
        }
        else if (allowBlank)
        {
            strcpy(buf, "-");
            return;
        }
        else
        {
            printf("This field cannot be empty. Try again.\n");
        }
    }
}

int readDuration(void)
{
    char line[MAX_LINE];
    int minutes;
    int seconds;
    int total;
    char extra;

    while (1)
    {
        readLine(line, sizeof(line));

        if (sscanf(line, "%d:%d %c", &minutes, &seconds, &extra) == 2 && minutes >= 0 && minutes <= 120 && seconds >= 0 && seconds <= 59)
        {
            total = minutes * 60 + seconds;

            if (total >= 1 && total <= 120 * 60)
            {
                return total;
            }
        }

        printf("Invalid duration. Enter mm:ss from 0:01 to 120:00.\n");
    }
}

int confirm(char message[])
{
    char line[MAX_LINE];

    while (1)
    {
        printf("%s", message);
        readLine(line, sizeof(line));

        if (strcmp(line, "y") == 0 || strcmp(line, "Y") == 0)
        {
            return 1;
        }

        if (strcmp(line, "n") == 0 || strcmp(line, "N") == 0)
        {
            return 0;
        }

        printf("Please enter y or n.\n");
    }
}

void toLowerStr(char s[])
{
    int i;

    for (i = 0; s[i] != '\0'; i++)
    {
        s[i] = (char)tolower((unsigned char)s[i]);
    }
}

int containsIgnoreCase(char text[], char key[])
{
    char textCopy[MAX_TEXT];
    char keyCopy[MAX_TEXT];

    strcpy(textCopy, text);
    strcpy(keyCopy, key);
    toLowerStr(textCopy);
    toLowerStr(keyCopy);

    return strstr(textCopy, keyCopy) != NULL;
}

int compareIgnoreCase(char a[], char b[])
{
    int i = 0;
    int ca;
    int cb;

    while (a[i] != '\0' || b[i] != '\0')
    {
        ca = tolower((unsigned char)a[i]);
        cb = tolower((unsigned char)b[i]);

        if (ca != cb)
        {
            return ca - cb;
        }

        i++;
    }

    return 0;
}

void formatDuration(int seconds, char out[])
{
    sprintf(out, "%d:%02d", seconds / 60, seconds % 60);
}

char *plural(int n)
{
    if (n == 1)
    {
        return "";
    }

    return "s";
}

void pauseScreen(void)
{
    char line[MAX_LINE];

    printf("Press Enter to continue...");
    readLine(line, sizeof(line));
}

void libraryMenu(void)
{
    int choice;
    int playChoice;
    char line[MAX_LINE];
    char extra;

    do
    {
        printf("\n--- Song library ---\n");
        printf("  1. Add song   2. View all songs   3. Edit song   4. Delete song\n");
        printf("  5. View all albums   6. View all artists   0. Back\n");
        printf("Enter your choice: ");
        choice = getInt(0, 6);

        switch (choice)
        {
            case 1:
                addSong();
                break;
            case 2:
                viewAllSongs();

                if (songCount == 0)
                {
                    pauseScreen();
                    break;
                }

                /* Play asong straight from the list*/
                printf("\n  1. Play a song   0. Back\n");
                printf("Enter your choice (or just press Enter to go back): ");
                playChoice = -1;

                while (playChoice == -1)
                {
                    readLine(line, sizeof(line));

                    if (line[0] == '\0')
                    {
                        playChoice = 0;
                    }
                    else if (sscanf(line, "%d %c", &playChoice, &extra) != 1 || playChoice < 0 || playChoice > 1)
                    {
                        playChoice = -1;
                        printf("Invalid input. Enter a number from 0 to 1.\n");
                    }
                }

                if (playChoice == 1)
                {
                    playSong();
                    pauseScreen();
                }
                break;
            case 3:
                editSong();
                break;
            case 4:
                deleteSong();
                break;
            case 5:
                viewAllAlbums();
                break;
            case 6:
                viewAllArtists();
                break;
        }

        if (choice != 0 && choice != 2)
        {
            pauseScreen();
        }
    }
    while (choice != 0);
}

void playlistMenu(void)
{
    int choice;
    int index;

    do
    {
        printf("\n--- Playlists ---\n");
        printf("  1. Create   2. View all playlists   3. View one playlist   4. Add song\n");
        printf("  5. Remove song   6. Delete   0. Back\n");
        printf("Enter your choice: ");
        choice = getInt(0, 6);

        switch (choice)
        {
            case 1:
                createPlaylist();
                break;
            case 2:
                viewPlaylists();
                break;
            case 3:
                index = selectPlaylist();

                if (index != -1)
                {
                    showPlaylist(index);
                }

                break;
            case 4:
                addSongToPlaylist();
                break;
            case 5:
                removeSongFromPlaylist();
                break;
            case 6:
                deletePlaylist();
                break;
        }

        if (choice != 0)
        {
            pauseScreen();
        }
    }
    while (choice != 0);
}

void searchMenu(void)
{
    int choice;

    do
    {
        printf("\n--- Search ---\n");
        printf("  1. By title   2. By artist   3. By genre   4. By album   0. Back\n");
        printf("Enter your choice: ");
        choice = getInt(0, 4);

        if (choice != 0)
        {
            searchSongs(choice);
            pauseScreen();
        }
    }
    while (choice != 0);
}
