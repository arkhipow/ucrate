#include "device_test.hpp"

#include "gtest/gtest.h"

#include <utility>

TEST(device_test, default_constructor_creates_closed_device) {
	ucrate::device dev;

	EXPECT_FALSE(dev.is_open());
	EXPECT_EQ(dev.handle(), INVALID_HANDLE_VALUE);
	EXPECT_TRUE(dev.path().empty());
}

TEST(device_test, invalid_guid_fails_gracefully) {
	ucrate::device dev("not-a-valid-guid");

	EXPECT_FALSE(dev.is_open());
	EXPECT_EQ(dev.handle(), INVALID_HANDLE_VALUE);
	EXPECT_TRUE(dev.path().empty());

	auto paths = ucrate::device::enumerate("invalid-guid");

	EXPECT_TRUE(paths.empty());
}

TEST(device_test, nonexistent_guid_and_path_return_false) {
	ucrate::device dev;

	EXPECT_FALSE(dev.open("{00000000-0000-0000-0000-000000000000}"));
	EXPECT_FALSE(dev.is_open());
	EXPECT_FALSE(dev.open_path("\\\\?\\nonexistent_usb_camac_device_path"));
	EXPECT_FALSE(dev.is_open());
}

TEST(device_test, close_on_closed_device_is_safe) {
	ucrate::device dev;

	dev.close();
	dev.close();

	EXPECT_FALSE(dev.is_open());
}

TEST(device_test, move_semantics_transfer_ownership) {
	ucrate::device dev1;
	ucrate::device dev2(std::move(dev1));

	EXPECT_FALSE(dev1.is_open());
	EXPECT_FALSE(dev2.is_open());

	ucrate::device dev3;
	dev3 = std::move(dev2);

	EXPECT_FALSE(dev2.is_open());
	EXPECT_FALSE(dev3.is_open());
}