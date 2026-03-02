#include "myfins.h"


static uchar seqNumber[256];

ushort FinsMessage::setTransId(short num)
{
    if (num < 0){
        transId_hi = seqNumber[getSID()]++;
    } else {
        transId_hi = num & 0xFF;
    }
    return getTransId();

}
ushort FinsMessage::getTransId() const
{
    return transId_hi * 0x100 + getSID();
}
