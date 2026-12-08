#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include "AppointmentManager.h"

// setup the data storage for saving and loading provider information
class DataStorage {
public:
    static void saveProviders(const AppointmentManager& manager);
    static void loadProviders(AppointmentManager& manager);
    
    static void savePatients(const AppointmentManager& manager);
    static void loadPatients(AppointmentManager& manager);
};

#endif