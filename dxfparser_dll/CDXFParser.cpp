#include "CDXFParser.h"
#include "../src/libdxfrw.h"
#include "../src/drw_interface.h"
#include "../src/drw_entities.h"
#include "../src/drw_objects.h"
#include "../src/drw_header.h"
#include <codecvt>
#include <locale>

// Helper functions for string conversion
std::string CDXFParser::wstring_to_utf8(const std::wstring& ws) {
	std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
	return converter.to_bytes(ws);
}

std::wstring CDXFParser::utf8_to_wstring(const std::string& s) {
	std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
	return converter.from_bytes(s);
}

CDXFParser::CDXFParser() : m_dxfRW(nullptr) {
}

CDXFParser::~CDXFParser() {
	if (m_dxfRW) {
		delete m_dxfRW;
		m_dxfRW = nullptr;
	}
}

bool CDXFParser::parseFile(const std::wstring& filepath) {
	// Clean up previous instance
	if (m_dxfRW) {
		delete m_dxfRW;
		m_dxfRW = nullptr;
	}
	
	// Clear stored entities
	m_entitiesByLayer.clear();
	m_layerEntityCounts.clear();
	
	// Convert wide string path to UTF-8 for libdxfrw
	std::string utf8Path = wstring_to_utf8(filepath);
	
	// Create dxfRW instance
	m_dxfRW = new dxfRW(utf8Path.c_str());
	
	// Parse the file - this class acts as the DRW_Interface
	bool result = m_dxfRW->read(this, false);
	
	return result;
}

void CDXFParser::getLayerEntities(const std::wstring& layerName, 
	std::vector<std::shared_ptr<IDxfObject>>& entities) {
	
	entities.clear();
	std::string utf8Layer = wstring_to_utf8(layerName);
	
	auto it = m_entitiesByLayer.find(utf8Layer);
	if (it != m_entitiesByLayer.end()) {
		entities = it->second;
	}
}

void CDXFParser::classifyLayers(std::map<std::wstring, std::wstring>& entities) {
	entities.clear();
	for (const auto& pair : m_entitiesByLayer) {
		std::wstring layerName = utf8_to_wstring(pair.first);
		std::wstring count = std::to_wstring(pair.second.size());
		entities[layerName] = count;
	}
}

// ============================================================================
// DRW_Interface callback implementations
// ============================================================================

void CDXFParser::addHeader(const DRW_Header* data) {
	// Header information parsed - not needed for basic entity extraction
}

void CDXFParser::addLType(const DRW_LType& data) {
	// Line type table entry - not needed for basic entity extraction
}

void CDXFParser::addLayer(const DRW_Layer& data) {
	// Layer table entry - track layer names
	std::wstring layerName = utf8_to_wstring(data.name);
	m_layerEntityCounts[layerName] = L"0"; // Initialize with 0, will be updated by entities
}

void CDXFParser::addDimStyle(const DRW_Dimstyle& data) {
	// Dimension style - not needed
}

void CDXFParser::addVport(const DRW_Vport& data) {
	// Viewport - not needed
}

void CDXFParser::addTextStyle(const DRW_Textstyle& data) {
	// Text style - not needed
}

void CDXFParser::addAppId(const DRW_AppId& data) {
	// Application ID - not needed
}

void CDXFParser::addBlock(const DRW_Block& data) {
	// Block definition start - not needed for basic extraction
}

void CDXFParser::setBlock(const int handle) {
	// Switch to different block - not needed
}

void CDXFParser::endBlock() {
	// Block definition end - not needed
}

void CDXFParser::addPoint(const DRW_Point& data) {
	// Point entity - not requested in user's header (only Line, Arc, Circle)
}

void CDXFParser::addLine(const DRW_Line& data) {
	// Line entity - extract and store by layer
	auto lineObj = std::make_shared<CDxfLine>();
	lineObj->type = DXFLINE;
	lineObj->color = data.color;
	lineObj->start.x = data.basePoint.x;
	lineObj->start.y = data.basePoint.y;
	lineObj->start.z = data.basePoint.z;
	lineObj->end.x = data.secPoint.x;
	lineObj->end.y = data.secPoint.y;
	lineObj->end.z = data.secPoint.z;
	
	std::string layerName = data.layer;
	m_entitiesByLayer[layerName].push_back(lineObj);
}

void CDXFParser::addRay(const DRW_Ray& data) {
	// Ray entity - not requested
}

void CDXFParser::addXline(const DRW_Xline& data) {
	// Construction line - not requested
}

void CDXFParser::addArc(const DRW_Arc& data) {
	// Arc entity - extract and store by layer
	auto arcObj = std::make_shared<CDxfArc>();
	arcObj->type = DXFARC;
	arcObj->color = data.color;
	arcObj->center.x = data.basePoint.x;
	arcObj->center.y = data.basePoint.y;
	arcObj->center.z = data.basePoint.z;
	arcObj->radius = data.radious;
	arcObj->start_ang = data.staangle;
	arcObj->end_ang = data.endangle;
	
	std::string layerName = data.layer;
	m_entitiesByLayer[layerName].push_back(arcObj);
}

void CDXFParser::addCircle(const DRW_Circle& data) {
	// Circle entity - extract and store by layer
	auto circleObj = std::make_shared<CDxfCircle>();
	circleObj->type = DXFCIRCLE;
	circleObj->color = data.color;
	circleObj->center.x = data.basePoint.x;
	circleObj->center.y = data.basePoint.y;
	circleObj->center.z = data.basePoint.z;
	circleObj->radius = data.radious;
	
	std::string layerName = data.layer;
	m_entitiesByLayer[layerName].push_back(circleObj);
}

void CDXFParser::addEllipse(const DRW_Ellipse& data) {
	// Ellipse - not requested in user's header
}

void CDXFParser::addLWPolyline(const DRW_LWPolyline& data) {
	// Lightweight polyline - not requested
}

void CDXFParser::addPolyline(const DRW_Polyline& data) {
	// Polyline - not requested
}

void CDXFParser::addSpline(const DRW_Spline* data) {
	// Spline - not requested
}

void CDXFParser::addKnot(const DRW_Entity& data) {
	// Spline knot - not requested
}

void CDXFParser::addInsert(const DRW_Insert& data) {
	// Block insertion - not requested
}

void CDXFParser::addTrace(const DRW_Trace& data) {
	// Trace - not requested
}

void CDXFParser::add3dFace(const DRW_3Dface& data) {
	// 3D face - not requested
}

void CDXFParser::addSolid(const DRW_Solid& data) {
	// Solid - not requested
}

void CDXFParser::addMText(const DRW_MText& data) {
	// Multi-line text - not requested
}

void CDXFParser::addText(const DRW_Text& data) {
	// Text - not requested
}

void CDXFParser::addDimAlign(const DRW_DimAligned* data) {
	// Aligned dimension - not requested
}

void CDXFParser::addDimLinear(const DRW_DimLinear* data) {
	// Linear dimension - not requested
}

void CDXFParser::addDimRadial(const DRW_DimRadial* data) {
	// Radial dimension - not requested
}

void CDXFParser::addDimDiametric(const DRW_DimDiametric* data) {
	// Diametric dimension - not requested
}

void CDXFParser::addDimAngular(const DRW_DimAngular* data) {
	// Angular dimension - not requested
}

void CDXFParser::addDimAngular3P(const DRW_DimAngular3p* data) {
	// 3-point angular dimension - not requested
}

void CDXFParser::addDimOrdinate(const DRW_DimOrdinate* data) {
	// Ordinate dimension - not requested
}

void CDXFParser::addLeader(const DRW_Leader* data) {
	// Leader - not requested
}

void CDXFParser::addHatch(const DRW_Hatch* data) {
	// Hatch - not requested
}

void CDXFParser::addViewport(const DRW_Viewport& data) {
	// Viewport - not requested
}

void CDXFParser::addImage(const DRW_Image* data) {
	// Image - not requested
}

void CDXFParser::linkImage(const DRW_ImageDef* data) {
	// Image definition - not requested
}

void CDXFParser::addComment(const char* comment) {
	// Comment in DXF file - not needed
}

// Write methods - not needed for read-only parser
void CDXFParser::writeHeader(DRW_Header& data) {}
void CDXFParser::writeBlocks() {}
void CDXFParser::writeBlockRecords() {}
void CDXFParser::writeEntities() {}
void CDXFParser::writeLTypes() {}
void CDXFParser::writeLayers() {}
void CDXFParser::writeTextstyles() {}
void CDXFParser::writeVports() {}
void CDXFParser::writeDimstyles() {}
void CDXFParser::writeAppId() {}
