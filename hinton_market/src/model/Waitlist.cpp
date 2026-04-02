// #include "./headers/model/Waitlist.h"

// Waitlist::Waitlist(VendorCategory category, MarketDate* marketDate)
//     :category(category), marketDate(marketDate)
// {}


// VendorCategory Waitlist::getCategory() const {
//     return category;
// }


// const MarketDate* Waitlist::getMarketDate() const {
//     return marketDate;
// }


// // number of people in the waitlist
// int Waitlist::getNumPlacement() const {
//     return queue.size();
// }

// Vendor* Waitlist::getFirst(){
//     if (!queue.empty()) {
//         Vendor* firstVendor = queue.front()->getVendor();
//         return firstVendor;
//     }
//     return nullptr;
// }

// /**
//  * @brief Waitlist::isInWaitlist : Checks if a user is placed in the waitlist
//  * @param username: username of vendor to search
//  * @return int i, the position of the vendor in the waitlist otherwise -1 if not found
//  * (1-based index
//  */
// int Waitlist::isInWaitlist(const QString& username) {
//     auto it = std::find_if(queue.begin(), queue.end(), [&](const std::unique_ptr<WaitlistEntry>& entry) {
//             return entry->getVendor()->getUsername() == username;
//         });

//     // Iterators aren't integers, so we can't just return it. We need to convert that "pointer" back into an index
//     // This counts how many steps are between the start of the queue and the item we found. That count is the index
//     return (it != queue.end()) ? (*it)->getPos() : -1;
// }



// bool Waitlist::addToWaitlist(Vendor* vendor, MarketDate* marketDate) {
//     int vendor_pos_in_waitlist = this->getNumPlacement() + 1;

//     // initialize smart_ptr
//     std::unique_ptr<WaitlistEntry> vendor_entry(new WaitlistEntry(vendor_pos_in_waitlist, vendor, marketDate));

//     // use move as well when appending to transfer it into the queue
//     queue.push_back(std::move(vendor_entry));

//     return true;
// }


// /**
//  * @brief Waitlist::optOutOfWaitlist : Removes a vendor from the the waitlist
//  * @param vendor: vendor to get popped out of waitlist
//  * @return
//  *  ->  0 if removal is successful
//  *  ->  -1 if vendor was not in the waitlist
//  */
// int Waitlist::optOutOfWaitlist(const Vendor* targetVendor) {
//     // find the iterator for the vendor
//     auto it = std::find_if(queue.begin(), queue.end(),
//         [&](const std::unique_ptr<WaitlistEntry>& entry) {
//             return entry->getVendor()->getUsername() == targetVendor->getUsername();
//         }
//     );

//     // if not found, eixt
//     if (it == queue.end())
//         return -1;

//     // remove the pointer from the queue and get the next valid position
//     // erase() returns an iterator to the next element in the queue
//     auto nextIt = queue.erase(it);

//     // update the position for everyone behind the removed person
//     while (nextIt != queue.end()) {
//         (*nextIt)->setPos((*nextIt)->getPos() - 1);

//         Vendor* movedVendor = (*nextIt)->getVendor();
//         int     newPosition = (*nextIt)->getPos();

//         movedVendor->addNotification(new Notification(
//             "Good news! Your waitlist position for "
//             + marketDate->getDate()
//             + " improved to position "
//             + QString::number(newPosition),
//             NotificationCategory::System
//         ));

//         ++nextIt;
//     }

//     return 0;
// }
