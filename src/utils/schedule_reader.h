// src/utils/schedule_reader.h

#ifndef SCHEDULE_READER_H
#define SCHEDULE_READER_H

#include <Arduino.h>

struct UserSchedule {
    String uid;
    String name;
    String events[6];
    bool valid;
};

bool initScheduleFile();
UserSchedule findUserByUID(String uid);

#endif