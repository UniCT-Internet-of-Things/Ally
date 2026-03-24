#ifndef MACCONTAINER_H
#define MACCONTAINER_H
#include <StreamString.h>
#include <vector>
struct roomData {
  float anchorRSSI[4] = {-100, -100, -100, -100};
  int roomIndex;
  int isInside = 0;
};

class MACContainer {
public:
  String MAC;
  std::vector<roomData> roomsData;
  unsigned long lastSeen;
  void AddRoom(int index);
  roomData *GetRoom(int index);
};
#endif