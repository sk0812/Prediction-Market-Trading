add_executable(PredictionEngineTests
    OrderBookTests.cpp
)

target_link_libraries(PredictionEngineTests
    PRIVATE
        PredictionEngineLib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(PredictionEngineTests)
