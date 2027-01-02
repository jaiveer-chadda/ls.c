/// @file features/mode/xattr/plist/plist.c

#include <string.h>
#include <CoreFoundation/CoreFoundation.h>

#include "malloc.h"
#include "../_xattr.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

StringBuilder parse_bplist(const char *const data, const size_t len) {

	const CFDataRef input_data = CFDataCreate(NULL, (unsigned char*)data, (CFIndex)len);
	// I don't know why we're comparing a struct to `NULL`, but that's what was explicitly stated in the docs
	if (input_data == NULL) return NULL;

	/* ——————————————————————————————————————————————————————————————— */

	const CFPropertyListRef raw_plist = CFPropertyListCreateWithData(
		NULL, input_data, kCFPropertyListImmutable, NULL, NULL
	);

	if (raw_plist == NULL) {
		CFRelease(input_data);
		return NULL;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const CFDataRef xml_cf = CFPropertyListCreateData(NULL, raw_plist, kCFPropertyListXMLFormat_v1_0, 0, NULL);

	if (xml_cf == NULL) {
		CFRelease(raw_plist);
		CFRelease(input_data);

		return NULL;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const unformatted_xml = (char*)CFDataGetBytePtr(xml_cf); /** Unformatted XML String. */
	size_t xml_len = CFDataGetLength(xml_cf);

	/* ——————————————————————————————————————————————————————————————— */

	// now we need to remove the header from the unformatted xml string
	// the header looks something like:
	//		<?xml version="1.0" encoding="UTF-8"?>
	//		<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
	//		<plist version=...

	// I have to use `strnstr` here, since `unformatted_xml` isn't null-terminated,
	//	and so I can't have the search go beyond the end of the string
	const char *formatted_xml = strnstr(unformatted_xml, "<plist ", xml_len);

	// if we found `<plist`, then move the start of the string to that point,
	if (formatted_xml != NULL) {
		// and adjust the length accordingly
		xml_len -= formatted_xml - unformatted_xml;
	} else { // otherwise, just continue using the original, unformatted string
		formatted_xml = unformatted_xml;
	}

	// strip the trailing newline from `formatted_xml`, if it exists
	if (formatted_xml[xml_len - 1] == '\n') xml_len--;

	// allocate memory for the formatted string - +1 for the null terminator
	char *const output_str = memcpy(emalloc(xml_len + 1), formatted_xml, xml_len);
	// null-terminate `output_str`
	output_str[xml_len] = '\0';

	/* ——————————————————————————————————————————————————————————————— */

	CFRelease(xml_cf);

	StringBuilder sb_out = format_plist(output_str, xml_len);

	efree(output_str);
	return sb_out;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
