# Unit Tests

This directory contains unit tests for the Bloons TD project using Google Test (gtest).

## Structure

- `test_*.cpp` — Test files for different components
- Each test file should focus on a specific class or module

## Writing Tests

### Basic Test
```cpp
#include <gtest/gtest.h>
#include "MyClass.hpp"

TEST(MyClassTest, BasicFunctionality) {
  MyClass obj;
  EXPECT_EQ(obj.getValue(), expected);
}
```

### Test with Setup/Teardown
```cpp
class MyClassTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Called before each test
  }

  void TearDown() override {
    // Called after each test
  }
};

TEST_F(MyClassTest, TestName) {
  // Uses SetUp/TearDown
}
```

## Common Assertions

- `EXPECT_EQ(a, b)` — Equality (non-fatal)
- `ASSERT_EQ(a, b)` — Equality (fatal, stops test)
- `EXPECT_TRUE(condition)` — Boolean check
- `EXPECT_FLOAT_EQ(a, b)` — Floating point equality with tolerance
- `EXPECT_NO_THROW({...})` — Code doesn't throw exception

See [Google Test docs](https://google.github.io/googletest/) for more.

## Running Tests

```bash
# Build and run all tests
make test

# Or run the binary directly
./bin/tests

# Run specific test
./bin/tests --gtest_filter=MyClassTest.TestName
```

## Notes

- Tests that require SFML graphics may need special setup
- Keep tests focused on unit-testable logic, not rendering
- Use mocks/stubs for external dependencies when needed
- Tests should be fast (<100ms each)
