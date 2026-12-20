module filesystem;

import io;
import std.file;
import std.stdio;
import std.bitmanip;
import std.system;
import matrix;
import vertex;
import std.conv;

struct VertexData
{
	Vertex3D vertices [];
	uint indices [];
	float radius;
	vec3 centre;

	static opCall() 
	{
		VertexData out_;
		return out_;
	}
}

VertexData loadObject (const string path)
{
	InformOut("Loading \"" ~ path ~ "\"");
	
	if (!exists(path))
	{
		ErrorOut ("Failed to find file.");
		return VertexData();
	}

	//get End and Beginning.
	ubyte buffer [] = cast(ubyte[])read(path);

	if (!buffer.length)
	{
		ErrorOut ("Failed to open file.");
		return VertexData();
	}
	
	VertexData output;
	
	uint vertCount, vertCollisionCount, indexCount;
	float objectRadius;
	vec3 centrePoint;

	//vertnormuv values
	//collision values
	//indices


	vertCount		   = read!(uint, Endian.littleEndian)(buffer)/8;
	vertCollisionCount = read!(uint, Endian.littleEndian)(buffer);
	indexCount		   = read!(uint, Endian.littleEndian)(buffer);
	objectRadius	   = read!(float, Endian.littleEndian)(buffer);

	centrePoint.x	   = read!(float, Endian.littleEndian)(buffer);
	centrePoint.y	   = read!(float, Endian.littleEndian)(buffer);
	centrePoint.z	   = read!(float, Endian.littleEndian)(buffer);

	output.vertices.length=vertCount;
	output.indices.length=indexCount;
	output.radius=objectRadius;
	output.centre=centrePoint;

	for (uint i = 0; i < vertCount; ++i)
	{
		output.vertices[i].x=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].y=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].z=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].normx=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].normy=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].normz=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].u=read!(float, Endian.littleEndian)(buffer);
		output.vertices[i].v=read!(float, Endian.littleEndian)(buffer);
	}
	for (uint i = 0; i < vertCollisionCount; ++i) //Not used
	{
		read!(float, Endian.littleEndian)(buffer);
		read!(float, Endian.littleEndian)(buffer);
		read!(float, Endian.littleEndian)(buffer);
	}
	for (uint i = 0; i < indexCount; ++i)
	{
		output.indices[i]=read!(uint, Endian.littleEndian)(buffer);
	}

	
	return output;
}


string loadString(string path)
{
	if (!exists(path))
	{
		ErrorOut(path~" does not exist.");
		return "";
	}
	
	File file = File(path,"r");
	if (!file.isOpen())
	{
		ErrorOut("Could not open " ~ path);
		return "";
	}
	
	char [] out_ = new char [cast(uint)getSize(path)];
	return file.rawRead(out_).idup;
}