/**
 * @file test_dxfparser.cpp
 * @brief Unit tests for CDXFParser class
 */

#include <gtest/gtest.h>
#include "../CDXFParser.h"
#include "../dxfparser.h"
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <cmath>

// Test fixture for CDXFParser tests
class CDXFParserTest : public ::testing::Test {
protected:
    std::unique_ptr<CDXFParser> parser;
    std::wstring fixturePath;
    
    void SetUp() override {
        parser = std::make_unique<CDXFParser>();
        // Get the directory where the test executable is located
        // Fixtures are copied to the binary directory during CMake configuration
        fixturePath = L"/workspace/dxfparser_dll/build/tests/fixtures/";
    }
    
    void TearDown() override {
        parser.reset();
    }
    
    // Helper function to get test fixture path
    std::wstring GetFixturePath(const std::wstring& filename) {
        return fixturePath + filename;
    }
    
    // Helper for floating point comparison
    bool DoubleEquals(double a, double b, double epsilon = 0.001) {
        return std::abs(a - b) < epsilon;
    }
};

/**
 * Test: ParseNonExistentFile
 * Verify that parsing a non-existent file returns false
 */
TEST_F(CDXFParserTest, ParseNonExistentFile) {
    bool result = parser->parseFile(L"non_existent_file.dxf");
    EXPECT_FALSE(result) << "Parsing non-existent file should return false";
}

/**
 * Test: ParseSimpleDXFFile
 * Verify that a simple DXF file with lines, circles, and arcs can be parsed
 */
TEST_F(CDXFParserTest, ParseSimpleDXFFile) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    EXPECT_TRUE(result) << "Failed to parse simple.dxf";
}

/**
 * Test: ParseCompleteDXFFile
 * Verify that a complete DXF file with headers and tables can be parsed
 */
TEST_F(CDXFParserTest, ParseCompleteDXFFile) {
    std::wstring filepath = GetFixturePath(L"complete.dxf");
    bool result = parser->parseFile(filepath);
    EXPECT_TRUE(result) << "Failed to parse complete.dxf";
}

/**
 * Test: ExtractLineEntities
 * Verify that LINE entities are correctly extracted from DXF file
 */
TEST_F(CDXFParserTest, ExtractLineEntities) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer1", entities);
    
    // Count line entities
    int lineCount = 0;
    for (const auto& entity : entities) {
        if (entity->type == DXFLINE) {
            lineCount++;
        }
    }
    
    EXPECT_EQ(lineCount, 1) << "Expected 1 LINE entity in Layer1";
    
    // Verify line properties if found
    for (const auto& entity : entities) {
        if (entity->type == DXFLINE) {
            auto line = std::static_pointer_cast<CDxfLine>(entity);
            EXPECT_TRUE(DoubleEquals(line->start.x, 0.0));
            EXPECT_TRUE(DoubleEquals(line->start.y, 0.0));
            EXPECT_TRUE(DoubleEquals(line->end.x, 100.0));
            EXPECT_TRUE(DoubleEquals(line->end.y, 100.0));
            EXPECT_EQ(line->color, 7);
        }
    }
}

/**
 * Test: ExtractCircleEntities
 * Verify that CIRCLE entities are correctly extracted from DXF file
 */
TEST_F(CDXFParserTest, ExtractCircleEntities) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer1", entities);
    
    // Count circle entities
    int circleCount = 0;
    for (const auto& entity : entities) {
        if (entity->type == DXFCIRCLE) {
            circleCount++;
        }
    }
    
    EXPECT_EQ(circleCount, 1) << "Expected 1 CIRCLE entity in Layer1";
    
    // Verify circle properties if found
    for (const auto& entity : entities) {
        if (entity->type == DXFCIRCLE) {
            auto circle = std::static_pointer_cast<CDxfCircle>(entity);
            EXPECT_TRUE(DoubleEquals(circle->center.x, 50.0));
            EXPECT_TRUE(DoubleEquals(circle->center.y, 50.0));
            EXPECT_TRUE(DoubleEquals(circle->radius, 25.0));
            EXPECT_EQ(circle->color, 5);
        }
    }
}

/**
 * Test: ExtractArcEntities
 * Verify that ARC entities are correctly extracted from DXF file
 */
TEST_F(CDXFParserTest, ExtractArcEntities) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer2", entities);
    
    // Count arc entities
    int arcCount = 0;
    for (const auto& entity : entities) {
        if (entity->type == DXFARC) {
            arcCount++;
        }
    }
    
    EXPECT_EQ(arcCount, 1) << "Expected 1 ARC entity in Layer2";
    
    // Verify arc properties if found
    for (const auto& entity : entities) {
        if (entity->type == DXFARC) {
            auto arc = std::static_pointer_cast<CDxfArc>(entity);
            EXPECT_TRUE(DoubleEquals(arc->center.x, 10.0));
            EXPECT_TRUE(DoubleEquals(arc->center.y, 10.0));
            EXPECT_TRUE(DoubleEquals(arc->radius, 15.0));
            // Note: Angles are stored in radians by libdxfrw
            // 0 degrees = 0.0 radians, 90 degrees = π/2 ≈ 1.5708 radians
            EXPECT_TRUE(DoubleEquals(arc->start_ang, 0.0));
            EXPECT_TRUE(DoubleEquals(arc->end_ang, M_PI / 2.0, 0.01));
            EXPECT_EQ(arc->color, 3);
        }
    }
}

/**
 * Test: ClassifyLayers
 * Verify that layers are correctly classified with entity counts
 */
TEST_F(CDXFParserTest, ClassifyLayers) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::map<std::wstring, std::wstring> layerInfo;
    parser->classifyLayers(layerInfo);
    
    // Should have at least Layer1 and Layer2
    EXPECT_GE(layerInfo.size(), 2) << "Expected at least 2 layers";
    
    // Check if Layer1 exists
    auto it1 = layerInfo.find(L"Layer1");
    EXPECT_NE(it1, layerInfo.end()) << "Layer1 not found";
    
    // Check if Layer2 exists
    auto it2 = layerInfo.find(L"Layer2");
    EXPECT_NE(it2, layerInfo.end()) << "Layer2 not found";
}

/**
 * Test: MultipleEntitiesPerLayer
 * Verify that multiple entities on the same layer are all extracted
 */
TEST_F(CDXFParserTest, MultipleEntitiesPerLayer) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer2", entities);
    
    // Layer2 should have 2 entities (1 ARC + 1 LINE)
    EXPECT_EQ(entities.size(), 2) << "Expected 2 entities in Layer2";
}

/**
 * Test: EmptyLayerQuery
 * Verify that querying a non-existent layer returns empty vector
 */
TEST_F(CDXFParserTest, EmptyLayerQuery) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"NonExistentLayer", entities);
    
    EXPECT_TRUE(entities.empty()) << "Expected empty vector for non-existent layer";
}

/**
 * Test: EntityTypeValues
 * Verify that entity type enum values are correct
 */
TEST_F(CDXFParserTest, EntityTypeValues) {
    EXPECT_EQ(DXFLINE, 0) << "DXFLINE should be 0";
    EXPECT_EQ(DXFARC, 1) << "DXFARC should be 1";
    EXPECT_EQ(DXFCIRCLE, 2) << "DXFCIRCLE should be 2";
}

/**
 * Test: RepeatedParse
 * Verify that parser can be reused to parse multiple files
 */
TEST_F(CDXFParserTest, RepeatedParse) {
    // Parse first file
    std::wstring filepath1 = GetFixturePath(L"simple.dxf");
    bool result1 = parser->parseFile(filepath1);
    ASSERT_TRUE(result1) << "Failed to parse first file";
    
    std::map<std::wstring, std::wstring> layers1;
    parser->classifyLayers(layers1);
    size_t count1 = layers1.size();
    
    // Parse second file
    std::wstring filepath2 = GetFixturePath(L"complete.dxf");
    bool result2 = parser->parseFile(filepath2);
    ASSERT_TRUE(result2) << "Failed to parse second file";
    
    std::map<std::wstring, std::wstring> layers2;
    parser->classifyLayers(layers2);
    size_t count2 = layers2.size();
    
    // Both should have layers
    EXPECT_GT(count1, 0);
    EXPECT_GT(count2, 0);
}

/**
 * Test: EntityColorProperty
 * Verify that entity color property is correctly extracted
 */
TEST_F(CDXFParserTest, EntityColorProperty) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer1", entities);
    
    // Verify all entities have valid color values (0-256)
    for (const auto& entity : entities) {
        EXPECT_GE(entity->color, 0) << "Color should be >= 0";
        EXPECT_LE(entity->color, 256) << "Color should be <= 256";
    }
}

/**
 * Test: LineCoordinates
 * Verify that LINE entity start and end coordinates are correct
 */
TEST_F(CDXFParserTest, LineCoordinates) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    bool result = parser->parseFile(filepath);
    ASSERT_TRUE(result) << "Failed to parse DXF file";
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    parser->getLayerEntities(L"Layer2", entities);
    
    // Find the LINE entity in Layer2
    for (const auto& entity : entities) {
        if (entity->type == DXFLINE) {
            auto line = std::static_pointer_cast<CDxfLine>(entity);
            EXPECT_TRUE(DoubleEquals(line->start.x, 0.0));
            EXPECT_TRUE(DoubleEquals(line->start.y, 50.0));
            EXPECT_TRUE(DoubleEquals(line->end.x, 50.0));
            EXPECT_TRUE(DoubleEquals(line->end.y, 50.0));
        }
    }
}
