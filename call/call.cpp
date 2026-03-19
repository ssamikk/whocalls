#include "call.h"

Call::Call() {}

unsigned long Call::getDuration() const
{
    return duration;
}

void Call::setDuration(unsigned long newDuration)
{
    duration = newDuration;
}

QDateTime Call::getDateTime() const
{
    return dateTime;
}

void Call::setDateTime(const QDateTime &newDateTime)
{
    dateTime = newDateTime;
}

QString Call::getNumberA() const
{
    return numberA;
}

void Call::setNumberA(const QString &newNumberA)
{
    numberA = newNumberA;
}

QString Call::getNumberB() const
{
    return numberB;
}

void Call::setNumberB(const QString &newNumberB)
{
    numberB = newNumberB;
}

bool Call::getCompleted() const
{
    return completed;
}

void Call::setCompleted(bool newCompleted)
{
    completed = newCompleted;
}

bool Call::getSelected() const
{
    return selected;
}

void Call::setSelected(bool newSelected)
{
    selected = newSelected;
}
