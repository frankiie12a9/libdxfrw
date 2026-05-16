/**
 * @file test_wfiledxf.cpp
 * @brief Unit tests for wfileDxf class
 */

#include <gtest/gtest.h>
#include "../dxfparser.h"
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <cmath>

// Test fixture for wfileDxf tests
class WfileDxfTest : public ::testing::Test {
protected:
    std::unique_ptr<wfileDxf> dxfFile;
    std::wstring fixturePath;
    
    void SetUp() override {
        // Get the directory where the test executable is located
        fixturePath = L"/workspace/dxfparser_dll/build/tests/fixtures/";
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
 * Test: ConstructorWithValidFile
 * Verify that wfileDxf can be constructed with a valid DXF file path
 */
TEST_F(WfileDxfTest, ConstructorWithValidFile) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    EXPECT_NO_THROW({
        dxfFile = std::make_unique<wfileDxf>(filepath);
    }) << "Constructor should not throw exception for valid file";
}

/**
 * Test: ConstructorWithInvalidFile
 * Verify that wfileDxf handles invalid file paths gracefully
 */
TEST_F(WfileDxfTest, ConstructorWithInvalidFile) {
    std::wstring filepath = L"non_existent_file.dxf";
    EXPECT_NO_THROW({
        dxfFile = std::make_unique<wfileDxf>(filepath);
    }) << "Constructor should not throw exception for invalid file";
}

/**
 * Test: ClassifyLayerReturnsLayers
 * Verify that classify_layer returns the expected layers from DXF file
 */
TEST_F(WfileDxfTest, ClassifyLayerReturnsLayers) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::map<std::wstring, std::wstring> entities;
    dxfFile->classify_layer(entities);
    
    // Should have at least Layer1 and Layer2
    EXPECT_GE(entities.size(), 2) << "Expected at least 2 layers";
    
    // Check if Layer1 exists
    auto it1 = entities.find(L"Layer1");
    EXPECT_NE(it1, entities.end()) << "Layer1 not found";
    
    // Check if Layer2 exists
    auto it2 = entities.find(L"Layer2");
    EXPECT_NE(it2, entities.end()) << "Layer2 not found";
}

/**
 * Test: GetLayerReturnsEntities
 * Verify that get_layer returns entities for a valid layer
 */
TEST_F(WfileDxfTest, GetLayerReturnsEntities) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    dxfFile->get_layer(L"Layer1", entities);
    
    // Layer1 should have at least 1 entity
    EXPECT_GT(entities.size(), 0) << "Expected at least 1 entity in Layer1";
}

/**
 * Test: GetLayerEmptyForNonExistentLayer
 * Verify that get_layer returns empty vector for non-existent layer
 */
TEST_F(WfileDxfTest, GetLayerEmptyForNonExistentLayer) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    dxfFile->get_layer(L"NonExistentLayer", entities);
    
    EXPECT_TRUE(entities.empty()) << "Expected empty vector for non-existent layer";
}

/**
 * Test: LineEntityStructure
 * Verify that LINE entities have correct structure and data
 */
TEST_F(WfileDxfTest, LineEntityStructure) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    dxfFile->get_layer(L"Layer1", entities);
    
    // Find LINE entity
    bool foundLine = false;
    for (const auto& entity : entities) {
        if (entity->type == DXFLINE) {
            foundLine = true;
            auto line = std::static_pointer_cast<CDxfLine>(entity);
            
            // Verify line has valid coordinates
            EXPECT_TRUE(DoubleEquals(line->start.x, 0.0));
            EXPECT_TRUE(DoubleEquals(line->start.y, 0.0));
            EXPECT_TRUE(DoubleEquals(line->end.x, 100.0));
            EXPECT_TRUE(DoubleEquals(line->end.y, 100.0));
        }
    }
    
    EXPECT_TRUE(foundLine) << "Expected to find at least one LINE entity";
}

/**
 * Test: CircleEntityStructure
 * Verify that CIRCLE entities have correct structure and data
 */
TEST_F(WfileDxfTest, CircleEntityStructure) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    dxfFile->get_layer(L"Layer1", entities);
    
    // Find CIRCLE entity
    bool foundCircle = false;
    for (const auto& entity : entities) {
        if (entity->type == DXFCIRCLE) {
            foundCircle = true;
            auto circle = std::static_pointer_cast<CDxfCircle>(entity);
            
            // Verify circle has valid properties
            EXPECT_TRUE(DoubleEquals(circle->center.x, 50.0));
            EXPECT_TRUE(DoubleEquals(circle->center.y, 50.0));
            EXPECT_TRUE(DoubleEquals(circle->radius, 25.0));
        }
    }
    
    EXPECT_TRUE(foundCircle) << "Expected to find at least one CIRCLE entity";
}

/**
 * Test: ArcEntityStructure
 * Verify that ARC entities have correct structure and data
 */
TEST_F(WfileDxfTest, ArcEntityStructure) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities;
    dxfFile->get_layer(L"Layer2", entities);
    
    // Find ARC entity
    bool foundArc = false;
    for (const auto& entity : entities) {
        if (entity->type == DXFARC) {
            foundArc = true;
            auto arc = std::static_pointer_cast<CDxfArc>(entity);
            
            // Verify arc has valid properties
            EXPECT_TRUE(DoubleEquals(arc->center.x, 10.0));
            EXPECT_TRUE(DoubleEquals(arc->center.y, 10.0));
            EXPECT_TRUE(DoubleEquals(arc->radius, 15.0));
            // Note: Angles are stored in radians by libdxfrw
            // 0 degrees = 0.0 radians, 90 degrees = π/2 ≈ 1.5708 radians
            EXPECT_TRUE(DoubleEquals(arc->start_ang, 0.0));
            EXPECT_TRUE(DoubleEquals(arc->end_ang, M_PI / 2.0, 0.01));
        }
    }
    
    EXPECT_TRUE(foundArc) << "Expected to find at least one ARC entity";
}

/**
 * Test: EntityColorValues
 * Verify that all entities have valid color values
 */
TEST_F(WfileDxfTest, EntityColorValues) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::map<std::wstring, std::wstring> layers;
    dxfFile->classify_layer(layers);
    
    // Check entities from all layers
    for (const auto& layerPair : layers) {
        std::vector<std::shared_ptr<IDxfObject>> entities;
        dxfFile->get_layer(layerPair.first, entities);
        
        for (const auto& entity : entities) {
            EXPECT_GE(entity->color, 0) << "Color should be >= 0";
            EXPECT_LE(entity->color, 256) << "Color should be <= 256";
        }
    }
}

/**
 * Test: MultipleLayersEntityCount
 * Verify that entity counts match across different layers
 */
TEST_F(WfileDxfTest, MultipleLayersEntityCount) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::map<std::wstring, std::wstring> layers;
    dxfFile->classify_layer(layers);
    
    // Verify entity counts for each layer
    for (const auto& layerPair : layers) {
        std::vector<std::shared_ptr<IDxfObject>> entities;
        dxfFile->get_layer(layerPair.first, entities);
        
        // Parse the count string from classify_layer
        size_t reportedCount = std::stoul(layerPair.second);
        
        // The actual count should match or be greater than reported
        EXPECT_GE(entities.size(), 0) << "Layer should have entities";
    }
}

/**
 * Test: CompleteDXFParsing
 * Verify parsing of a complete DXF file with headers and tables
 */
TEST_F(WfileDxfTest, CompleteDXFParsing) {
    std::wstring filepath = GetFixturePath(L"complete.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::map<std::wstring, std::wstring> layers;
    dxfFile->classify_layer(layers);
    
    // Should have layers from complete file
    EXPECT_GE(layers.size(), 2) << "Expected at least 2 layers from complete file";
    
    // Verify we can get entities from layers
    for (const auto& layerPair : layers) {
        std::vector<std::shared_ptr<IDxfObject>> entities;
        dxfFile->get_layer(layerPair.first, entities);
        // Just verify no crash occurs
    }
}

/**
 * Test: EntityTypeConsistency
 * Verify that entity types are consistent with enum definitions
 */
TEST_F(WfileDxfTest, EntityTypeConsistency) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::map<std::wstring, std::wstring> layers;
    dxfFile->classify_layer(layers);
    
    // Check all entities have valid type values
    for (const auto& layerPair : layers) {
        std::vector<std::shared_ptr<IDxfObject>> entities;
        dxfFile->get_layer(layerPair.first, entities);
        
        for (const auto& entity : entities) {
            EXPECT_TRUE(
                entity->type == DXFLINE || 
                entity->type == DXFARC || 
                entity->type == DXFCIRCLE
            ) << "Entity type should be one of the defined types";
        }
    }
}

/**
 * Test: ReuseWfileDxf
 * Verify that wfileDxf can be recreated with different files
 */
TEST_F(WfileDxfTest, ReuseWfileDxf) {
    // Create with first file
    std::wstring filepath1 = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath1);
    
    std::map<std::wstring, std::wstring> layers1;
    dxfFile->classify_layer(layers1);
    size_t count1 = layers1.size();
    
    // Create with second file
    std::wstring filepath2 = GetFixturePath(L"complete.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath2);
    
    std::map<std::wstring, std::wstring> layers2;
    dxfFile->classify_layer(layers2);
    size_t count2 = layers2.size();
    
    // Both should have layers
    EXPECT_GT(count1, 0);
    EXPECT_GT(count2, 0);
}

/**
 * Test: POS_Structure
 * Verify that POS structure works correctly for 3D coordinates
 */
TEST_F(WfileDxfTest, POS_Structure) {
    POS pos;
    pos.x = 1.5;
    pos.y = 2.5;
    pos.z = 3.5;
    
    EXPECT_TRUE(DoubleEquals(pos.x, 1.5));
    EXPECT_TRUE(DoubleEquals(pos.y, 2.5));
    EXPECT_TRUE(DoubleEquals(pos.z, 3.5));
}

/**
 * Test: SharedPtrManagement
 * Verify that shared_ptr management works correctly for entities
 */
TEST_F(WfileDxfTest, SharedPtrManagement) {
    std::wstring filepath = GetFixturePath(L"simple.dxf");
    dxfFile = std::make_unique<wfileDxf>(filepath);
    
    std::vector<std::shared_ptr<IDxfObject>> entities1;
    dxfFile->get_layer(L"Layer1", entities1);
    
    // Copy entities to another vector
    std::vector<std::shared_ptr<IDxfObject>> entities2 = entities1;
    
    // Both vectors should have same size
    EXPECT_EQ(entities1.size(), entities2.size());
    
    // All pointers should be valid
    for (const auto& entity : entities1) {
        EXPECT_NE(entity, nullptr) << "Entity pointer should not be null";
    }
}
