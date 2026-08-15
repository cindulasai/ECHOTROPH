#include "core/FixedVector.h"
#include "core/RingBuffer.h"
#include "core/SpscQueue.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("fixed vector refuses overflow without allocation", "[core][containers]") {
    echotroph::FixedVector<int, 2> values;
    REQUIRE(values.tryPush(3));
    REQUIRE(values.tryPush(7));
    REQUIRE_FALSE(values.tryPush(9));
    REQUIRE(values.size() == 2);
    REQUIRE(values[0] == 3);
    REQUIRE(values[1] == 7);
    values.clear();
    REQUIRE(values.empty());
}

TEST_CASE("ring buffer uses newest sample as delay zero", "[core][containers]") {
    echotroph::RingBuffer<float, 4> ring;
    ring.push(1.0F);
    ring.push(2.0F);
    ring.push(3.0F);
    REQUIRE(ring.readDelay(0) == 3.0F);
    REQUIRE(ring.readDelay(1) == 2.0F);
    ring.push(4.0F);
    ring.push(5.0F);
    REQUIRE(ring.readDelay(0) == 5.0F);
    REQUIRE(ring.readDelay(3) == 2.0F);
}

TEST_CASE("SPSC queue preserves order and reports overflow", "[core][containers]") {
    echotroph::SpscQueue<int, 4> queue;
    REQUIRE(queue.tryPush(1));
    REQUIRE(queue.tryPush(2));
    REQUIRE(queue.tryPush(3));
    REQUIRE_FALSE(queue.tryPush(4));

    int value = 0;
    REQUIRE(queue.tryPop(value));
    REQUIRE(value == 1);
    REQUIRE(queue.tryPop(value));
    REQUIRE(value == 2);
    REQUIRE(queue.tryPush(4));
    REQUIRE(queue.tryPop(value));
    REQUIRE(value == 3);
    REQUIRE(queue.tryPop(value));
    REQUIRE(value == 4);
    REQUIRE_FALSE(queue.tryPop(value));
}
