/*
 * Copyright 2026, Felipe De Bene.
 * Copyright 2027, The RenkuOS authors.
 * SPDX-License-Identifier: MIT
 */
#ifndef _REMOTE_DEVICE_ADDRESS_TYPE_H_
#define _REMOTE_DEVICE_ADDRESS_TYPE_H_


#include <Message.h>
#include <SupportDefs.h>


// The LE address type of a device never seen on LE.
static const uint8 kNoAddressType = 0xff;


/*!	Saves an LE address type (0 public, 1 random) into a persisted device
	message; classic devices omit the field so older layouts stay identical.
*/
static inline void
SaveRemoteAddressType(BMessage& device, uint8 addressType)
{
	if (addressType != kNoAddressType)
		device.AddUInt8("address_type", addressType);
}


/*!	Loads the LE address type from a persisted device message. Older files
	carry no "address_type" field, and BMessage::FindUInt8() zeroes its output
	when absent (where 0 means LE public), so absence maps to kNoAddressType.
*/
static inline uint8
LoadRemoteAddressType(const BMessage& device)
{
	uint8 addressType = kNoAddressType;
	if (device.FindUInt8("address_type", &addressType) != B_OK)
		return kNoAddressType;
	return addressType;
}


/*!	Whether a persisted remote device may be paged by the classic BR/EDR
	reconnect path: never an LE device.
*/
static inline bool
CanClassicReconnect(uint8 addressType, bool disconnected, bool hasLinkKey)
{
	return addressType == kNoAddressType && disconnected && hasLinkKey;
}


#endif	// _REMOTE_DEVICE_ADDRESS_TYPE_H_
