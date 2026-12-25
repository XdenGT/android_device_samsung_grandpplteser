/*
 *  Copyright (c) 2018, The Lineage Project. All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions are
 *  met:
 *
 * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above
 *     copyright notice, this list of conditions and the following
 *     disclaimer in the documentation and/or other materials provided
 *     with the distribution.
 *
 * Neither the name of The Linux Foundation nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 *  WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 *  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 *  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 *  BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 *  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 *  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 *  BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 *  WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 *  OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 *  IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <string>

#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android-base/strings.h>

#include "log.h"
#include "property_service.h"
#include "util.h"
#include "vendor_init.h"

using android::base::GetProperty;
using android::init::property_set;

/*
 * Samsung Galaxy J2 Prime / Grand Prime Plus variants.
 *
 * This tree targets the single-SIM SM-G532F (grandpplteser).  The other
 * regional variants are intentionally not advertised here.
 */
struct device_variant {
	const char* bootloader;
	const char* model;
	const char* product_name;
	const char* product_device;
};

static const device_variant variants[] = {
	{
		"G532F",
		"SM-G532F",
		"grandpplteser",
		"grandpplte"
	}
};

/*
 * Override a read-only Android property.
 *
 * This is intentionally kept compatible with the implementation
 * already used by this LineageOS 15.1 device tree.
 *
 * __system_property_update() cannot safely update a "long" property
 * (a property whose value is >= PROP_VALUE_MAX): it overwrites the
 * out-of-line value offset while leaving the long-property flag set,
 * so later readers follow a bogus pointer.  Leave such properties
 * alone; the value from build.prop is already valid.
 */
static void property_override(const char* prop, const char* value) {
	std::string current = GetProperty(prop, "");

	if (current.size() >= PROP_VALUE_MAX || strlen(value) >= PROP_VALUE_MAX) {
		LOG(WARNING) << "Skipping override of long property '" << prop << "'";
		return;
	}

	prop_info* pi;

	pi = const_cast<prop_info*>(__system_property_find(prop));

	if (pi != nullptr) {
		__system_property_update(pi, value, strlen(value));
	} else {
		__system_property_add(
			prop,
			strlen(prop),
			value,
			strlen(value)
		);
	}
}

/*
 * Set both regular and vendor product properties.
 *
 * Existing tree already uses:
 *
 *   ro.product.*
 *   ro.vendor.product.*
 */
static void property_override_dual(
	const char* system_prop,
	const char* vendor_prop,
	const char* value) {

	property_override(system_prop, value);
	property_override(vendor_prop, value);
}

/*
 * Configure single-SIM hardware.
 *
 * grandpplteser is single-SIM.  Dual-SIM state (dsds, rild2, gemini) is
 * intentionally not written here.
 */
static void init_single() {
	property_override(
		"ro.multisim.set_audio_params",
		"true"
	);

	property_override(
		"ro.multisim.simslotcount",
		"1"
	);

	property_override(
		"ro.telephony.ril.socket_name",
		"rild"
	);
}

/*
 * Find the actual J2 Prime hardware variant from the Samsung
 * bootloader string.
 */
static const device_variant* get_device_variant(
	const std::string& bootloader) {

	for (const auto& variant : variants) {
		if (bootloader.find(variant.bootloader) != std::string::npos) {
			return &variant;
		}
	}

	return nullptr;
}

/*
 * Set all model-dependent Android properties.
 */
static void set_device_properties(
	const device_variant& variant,
	const std::string& bootloader) {

	property_override_dual(
		"ro.product.name",
		"ro.vendor.product.name",
		variant.product_name
	);

	property_override_dual(
		"ro.product.device",
		"ro.vendor.product.device",
		variant.product_device
	);

	property_override_dual(
		"ro.product.model",
		"ro.vendor.product.model",
		variant.model
	);

	property_override(
		"ro.build.product",
		variant.product_device
	);

	/*
	 * ro.bootloader contains the Samsung AP/PDA revision.
	 *
	 * Example:
	 * G532FXWU1ASB1
	 */
	std::string fingerprint =
	"samsung/" +
	std::string(variant.product_name) + "/" +
	std::string(variant.product_device) +
	":6.0.1/MMB29T/" +
	bootloader +
	":user/release-keys";

	std::string description =
	std::string(variant.product_name) +
	"-user 6.0.1 MMB29T " +
	bootloader +
	" release-keys";

	property_override(
		"ro.build.fingerprint",
		fingerprint.c_str()
	);

	property_override(
		"ro.vendor.build.fingerprint",
		fingerprint.c_str()
	);

	property_override(
		"ro.build.description",
		description.c_str()
	);

	property_override(
		"ro.build.PDA",
		bootloader.c_str()
	);

	property_override(
		"ro.build.hidden_ver",
		bootloader.c_str()
	);

	std::string lineage_model = variant.model;

	property_override(
		"ro.lineage.device.model",
		lineage_model.c_str()
	);
}

void vendor_load_properties() {
	const std::string bootloader =
	GetProperty("ro.bootloader", "");

	const std::string platform =
	GetProperty("ro.board.platform", "");

	/*
	 * Make sure this libinit is running on the expected SoC.
	 */
	if (platform != ANDROID_TARGET) {
		return;
	}

	/*
	 * grandpplteser is single-SIM.  The old /proc/simslot_count probe
	 * and its dual-SIM fallback were removed on purpose.
	 */
	init_single();

	LOG(INFO) << "grandpplte: single-SIM configuration";

	/*
	 * Detect G532F.
	 */
	const device_variant* variant =
	get_device_variant(bootloader);

	if (variant != nullptr) {
		set_device_properties(*variant, bootloader);
	}
}
