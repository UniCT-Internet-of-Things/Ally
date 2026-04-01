#include "MACContainer.h"

void MACContainer::AddRoom(int index) {
  //controlla la presenza della stanza
  for (auto &room : roomsData) {
    if (room.roomIndex == index) {
      return; //se la trova esce
    }
  }
  
  // se non c'è la stanza la creo
  roomData newRoom;
  newRoom.roomIndex = index;
  roomsData.push_back(newRoom);
}

roomData *MACContainer::GetRoom(int index) {
  //passo il reference vero piuttosto che la copia
  for (auto &room : roomsData) {
    if (room.roomIndex == index) {
      return &room; //ritorna l'indirizzo dell'oggetto nel vector
    }
  }
  return nullptr;
}