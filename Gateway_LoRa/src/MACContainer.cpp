#include "MACContainer.h"
void MACContainer::AddRoom(int index) {
  bool isFound = false;
  for (std::vector<roomData>::iterator it = roomsData.begin();
       it != roomsData.end(); ++it) {
    if (it->roomIndex == index)
      isFound = true;
  }
  if (isFound == false) {
    roomData *newRoom = new roomData;
    newRoom->roomIndex = index;
    roomsData.push_back(*newRoom);
  }
}
roomData *MACContainer::GetRoom(int index) {
  for (std::vector<roomData>::iterator it = roomsData.begin();
       it != roomsData.end(); ++it) {
    if (it->roomIndex == index)
      return it.base();
  }
  return nullptr;
}