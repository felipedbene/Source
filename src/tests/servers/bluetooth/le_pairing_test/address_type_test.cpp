/*
 * Copyright 2027, The RenkuOS authors.
 * SPDX-License-Identifier: MIT
 */


/*!	Host test for RemoteDeviceAddressType.h: persisting and reloading LE
	address_type (0 public, 1 random) vs. classic devices (absent ->
	kNoAddressType, even though BMessage::FindUInt8() zeroes its out-param
	when missing), and verifying CanClassicReconnect() never allows classic
	paging of an LE device.
*/


#include <stdio.h>

#include "RemoteDeviceAddressType.h"


static int sFailures = 0;
static int sChecks = 0;


static void
Check(bool condition, const char* what)
{
	sChecks++;
	printf("%s: %s\n", condition ? "PASS" : "FAIL", what);
	if (!condition)
		sFailures++;
}


int
main()
{
	// Classic device: Save omits address_type; Load returns kNoAddressType
	// despite FindUInt8() zeroing its output on miss.
	{
		BMessage classic;
		SaveRemoteAddressType(classic, kNoAddressType);
		uint8 raw = 0x55;
		Check(classic.FindUInt8("address_type", &raw) != B_OK && raw == 0,
			"classic save omits address_type (and FindUInt8 zeroes on miss)");
		Check(LoadRemoteAddressType(classic) == kNoAddressType,
			"classic load returns kNoAddressType");
	}

	// Legacy paired-devices file with no address_type field at all.
	{
		BMessage legacy;
		Check(LoadRemoteAddressType(legacy) == kNoAddressType,
			"legacy message without address_type loads as kNoAddressType");
	}

	// LE public address (0x00) round-trips distinctly from kNoAddressType.
	{
		BMessage lePublic;
		SaveRemoteAddressType(lePublic, 0x00);
		uint8 raw = 0xff;
		Check(lePublic.FindUInt8("address_type", &raw) == B_OK && raw == 0x00,
			"LE public save writes address_type 0");
		Check(LoadRemoteAddressType(lePublic) == 0x00,
			"LE public load returns 0");
	}

	// LE static random address (0x01) round-trips cleanly.
	{
		BMessage leRandom;
		SaveRemoteAddressType(leRandom, 0x01);
		uint8 raw = 0xff;
		Check(leRandom.FindUInt8("address_type", &raw) == B_OK && raw == 0x01,
			"LE random save writes address_type 1");
		Check(LoadRemoteAddressType(leRandom) == 0x01,
			"LE random load returns 1");
	}

	// Classic reconnect guard: only classic disconnected devices with a key.
	Check(CanClassicReconnect(kNoAddressType, true, true),
		"classic disconnected paired device can classic-reconnect");
	Check(!CanClassicReconnect(kNoAddressType, false, true),
		"connected classic device is skipped by classic reconnect");
	Check(!CanClassicReconnect(kNoAddressType, true, false),
		"unpaired classic device is skipped by classic reconnect");
	Check(!CanClassicReconnect(0x00, true, true),
		"LE public device is refused by classic reconnect");
	Check(!CanClassicReconnect(0x01, true, true),
		"LE random device is refused by classic reconnect");

	printf("%d checks, %d failed\n", sChecks, sFailures);
	return sFailures == 0 ? 0 : 1;
}
