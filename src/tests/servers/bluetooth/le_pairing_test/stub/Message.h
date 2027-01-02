/*
 * Copyright 2026, Haiku, Inc.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 *
 * From air/OS (src/tests/kits/bluetooth/le_sc_crypto_test/stub).
 */
#ifndef _TEST_STUB_MESSAGE_H
#define _TEST_STUB_MESSAGE_H

#include <string.h>

#include <SupportDefs.h>

class BMessage {
public:
	BMessage(uint32 what = 0) : what(what), fUInt8Count(0) {}
	status_t AddInt32(const char*, int32) { return B_OK; }
	status_t AddString(const char*, const char*) { return B_OK; }

	status_t AddUInt8(const char* name, uint8 value)
	{
		if (fUInt8Count >= 8)
			return B_NO_MEMORY;
		fUInt8Fields[fUInt8Count].name = name;
		fUInt8Fields[fUInt8Count].value = value;
		fUInt8Count++;
		return B_OK;
	}

	status_t FindUInt8(const char* name, uint8* value) const
	{
		// Match Haiku's BMessage::FindUInt8(), which zeroes *value before lookup.
		*value = 0;
		for (int32 i = 0; i < fUInt8Count; i++) {
			if (strcmp(fUInt8Fields[i].name, name) == 0) {
				*value = fUInt8Fields[i].value;
				return B_OK;
			}
		}
		return B_ENTRY_NOT_FOUND;
	}

	uint32 what;

private:
	struct UInt8Field {
		const char*	name;
		uint8		value;
	};
	UInt8Field	fUInt8Fields[8];
	int32		fUInt8Count;
};

#endif
