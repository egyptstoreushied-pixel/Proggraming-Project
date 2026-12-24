#ifndef SAVE_H
#define SAVE_H

void SaveProfile(PROFILE profile);
int CheckIfProfileExist(PROFILE profile);
PROFILE LoadProfileData(PROFILE profile);
int generateGameId();
int checkIfGameIdTaken(int id);
void saveGameHistory(GAME *game, char *result);
int saveGame(GAME *game);
void removeGameSave(GAME *game);
int checkifgamesaveExist(int id);
int loadGame(int id, GAME *game);
int loadAllProfiles(PROFILE list[], int max);
#endif