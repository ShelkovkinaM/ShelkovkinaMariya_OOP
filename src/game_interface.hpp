#ifndef GAMEINTERFACE_H
#define GAMEINTERFACE_H

class GameInterface {
   public:
  virtual ~GameInterface() = default;
  virtual void StartGame() = 0;
  virtual void Update() = 0;
  virtual bool IsGameWon() = 0;
  virtual bool IsGameLost() = 0;

  virtual bool IsLevelChanged() = 0;
  virtual void ResetLevelChanged() = 0;
  virtual int GetCurrentLevelIndex() = 0;
  virtual void SetCurrentLevelIndex(int index) = 0;
  virtual void StartLoadedGame() = 0;
};

#endif