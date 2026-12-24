/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realengine:rooms.RoomManager_impl;
import :rooms.RoomManager;
import :rooms.Room;

namespace re {

RoomManager::RoomManager() {
}

Room* RoomManager::currentRoom() const {
    return m_currentRoom;
}

Room* RoomManager::goToRoom(std::size_t name, const RoomTransitionArguments& args) {
    for (auto& room : m_rooms) { // If name is valid
        if (room->name() == name) {
            if (m_currentRoom) {
                m_currentRoom->sessionEnd(); // End session of the current room
            }
            m_currentRoom = room.get();
            m_currentRoom->sessionStart(args); // And start its session
            break;
        }
    }
    return m_currentRoom;
}

} // namespace re
