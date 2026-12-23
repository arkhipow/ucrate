#include "transport_test.hpp"

#include "gtest/gtest.h"

TEST(transport_test, default_state_is_not_ready_when_device_is_closed) {
	ucrate::device dev;
	ucrate::transport io(dev);

	EXPECT_FALSE(io.is_ready());
	EXPECT_FALSE(io.set_timeout(500));
}

TEST(transport_test, operations_fail_when_device_is_closed) {
	ucrate::device dev;
	ucrate::transport io(dev);

	ucrate::request req(2);
	ucrate::response resp;

	EXPECT_FALSE(io.write(req));
	EXPECT_FALSE(io.read(resp, 8));
	EXPECT_FALSE(io.transfer(req, resp, 8));
	EXPECT_FALSE(io.transfer(req, resp, 0));
	EXPECT_EQ(resp.size(), 0u);
}

TEST(transport_test, zero_size_operations_return_false) {
	ucrate::device dev;
	ucrate::transport io(dev);

	ucrate::request empty_req;
	ucrate::response resp(4);

	EXPECT_FALSE(io.write(empty_req));
	EXPECT_FALSE(io.read(resp, 0));
	EXPECT_EQ(resp.size(), 4u);
}