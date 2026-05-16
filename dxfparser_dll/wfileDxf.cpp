#include "dxfparser.h"
#include "CDXFParser.h"

// Implementation of wfileDxf class from user's header

wfileDxf::wfileDxf(wstring filepath) {
	m_parser = make_unique<CDXFParser>();
	
	// Parse the DXF file
	m_parser->parseFile(filepath);
}

wfileDxf::~wfileDxf() {
	// unique_ptr will automatically clean up CDXFParser
}

void wfileDxf::classify_layer(map<wstring, wstring>& entities) {
	if (m_parser) {
		m_parser->classifyLayers(entities);
	}
}

void wfileDxf::get_layer(wstring layername, vector<shared_ptr<IDxfObject>>& entities) {
	if (m_parser) {
		m_parser->getLayerEntities(layername, entities);
	}
}
