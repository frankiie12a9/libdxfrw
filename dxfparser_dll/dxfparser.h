#pragma once
#include <memory>
#include <map>
#include <vector>
#include <string>
using namespace std;

enum DXFOBJECTTYPE
{
	DXFLINE,
	DXFARC,
	DXFCIRCLE,
};

class IDxfObject
{
public:
	int type;
	int color;
	virtual ~IDxfObject() = default;
};

class CDXFParser;

class wfileDxf 
{
public:
	wfileDxf(wstring filepath);
	virtual ~wfileDxf();

	void classify_layer(map<wstring, wstring>& entities);
	void get_layer(wstring layername, vector<shared_ptr<IDxfObject>>& entities);

private:
	unique_ptr<CDXFParser> m_parser; 
};

// OBJECTS
struct POS
{
	double x; double y; double z;
};

class CDxfLine : public IDxfObject
{
public:
	POS start;
	POS end;

	CDxfLine() { type = DXFLINE; }
};

class CDxfArc : public IDxfObject
{
public:
	POS center;
	double radius;
	double start_ang;
	double end_ang;

	CDxfArc() { type = DXFARC; }
};

class CDxfCircle : public IDxfObject
{
public:
	POS center;
	double radius;

	CDxfCircle() { type = DXFCIRCLE; }
};
