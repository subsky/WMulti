#ifndef DBCFILE_H
#define DBCFILE_H
#include <cassert>
#include <string>
#ifndef WOWNETEXPORT
#define WOWNETEXPORT __declspec(dllimport)
#endif
#include "../../WoWNet/BNetFactory.h"

class CDBCFile
{
public:
	CDBCFile(): data(0)
	{
	};
	~CDBCFile() {delete [] data;};

	// Open database. It must be openened before it can be used.
	void open(const std::string &filename)
	{
		CMPQHelper *helper = CBNetFactory::instance.GetMPQHelper();
		HANDLE hfile = NULL;
		CMPQ *mpq = helper->FileExists(filename.c_str(), hfile);
        if(!mpq || !hfile)
		{
			return;
		}
		unsigned char header[4];
		unsigned int na,nb,es,ss;
				
		mpq->ReadFile(hfile, header, 4); // Number of records
		assert(header[0]=='W' && header[1]=='D' && header[2]=='B' && header[3] == 'C');
		mpq->ReadFile(hfile, (unsigned char *)&na, 4); // Number of records
		mpq->ReadFile(hfile, (unsigned char *)&nb, 4); // Number of fields
		mpq->ReadFile(hfile, (unsigned char *)&es, 4); // Size of a record
		mpq->ReadFile(hfile, (unsigned char *)&ss, 4); // String size
	
		recordSize = es;
		recordCount = na;
		fieldCount = nb;
		stringSize = ss;
		assert(fieldCount*4 == recordSize);

		data = new unsigned char[recordSize * recordCount + stringSize];
		stringTable = data + recordSize * recordCount;
		mpq->ReadFile(hfile, data, recordSize * recordCount + stringSize);
		
		mpq->Close(hfile);
	};

	unsigned char * operator[](const uint32 index) const
	{
		 return (index >= recordCount)  ? NULL : data + recordSize * index; 
	};


	// Database exceptions
	// Iteration over database
	class Iterator;
	class Record
	{
	public:
		float getFloat(size_t field) const
		{
			assert(field < file.fieldCount);
			return *reinterpret_cast<float*>(offset+field*4);
		}
		unsigned int getUInt(size_t field) const
		{
			assert(field < file.fieldCount);
			return *reinterpret_cast<unsigned int*>(offset+field*4);
		}
		int getInt(size_t field) const
		{
			assert(field < file.fieldCount);
			return *reinterpret_cast<int*>(offset+field*4);
		}
		const char *getString(size_t field) const
		{
			assert(field < file.fieldCount);
			size_t stringOffset = getUInt(field);
			assert(stringOffset < file.stringSize);
			return reinterpret_cast<char*>(file.stringTable + stringOffset);
		}
		const char *retrieveString(size_t stringOffset) const
		{
			assert(stringOffset < file.stringSize);
			return reinterpret_cast<char*>(file.stringTable + stringOffset);
		}
		const char *getLocalizedString( size_t field, size_t locale = -1 ) const
		{
			size_t loc = locale;
			if( locale == -1 )
			{
				assert(field < file.fieldCount -  8 );
				for( loc = 0; loc < 8; loc++ )
				{
					size_t stringOffset = getUInt(field + loc);
					if( stringOffset != 0 )
						break;
				}
			}
			
			assert( field + loc < file.fieldCount );
			size_t stringOffset = getUInt( field + loc );
			assert( stringOffset < file.stringSize );
			return reinterpret_cast<char*>( file.stringTable + stringOffset );
		}
		unsigned char *getOffset() const {return offset;};
		Record & operator=(const Record &b)
		{
			offset = b.offset;
			file = b.file;
			return *this;
		}
		Record(CDBCFile &file) : file(file), offset(NULL) {};
	private:
		Record(CDBCFile &file, unsigned char *offset): file(file), offset(offset) {};
		unsigned char *offset;
		CDBCFile &file;

		friend class CDBCFile;
		friend class CDBCFile::Iterator;
	};
	/** Iterator that iterates over records
	*/
	class Iterator
	{
	public:
		Iterator(CDBCFile &file, unsigned char *offset): 
			record(file, offset) {}
		/// Advance (prefix only)
		Iterator & operator++() { 
			record.offset += record.file.recordSize;
			return *this; 
		}	
		/// Return address of current instance
		Record const & operator*() const { return record; }
		const Record* operator->() const {
			return &record;
		}
		/// Comparison
		bool operator==(const Iterator &b) const
		{
			return record.offset == b.record.offset;
		}
		bool operator!=(const Iterator &b) const
		{
			return record.offset != b.record.offset;
		}
	private:
		Record record;
	};

	// Get record by id
	Record getRecord(size_t id)
	{
		assert(data);
		return Record(*this, data + id*recordSize);
	};
	/// Get begin iterator over records
	Iterator begin()
	{
		assert(data);
		return Iterator(*this, data);
	};
	/// Get begin iterator over records
	Iterator end()
	{
		assert(data);
		return Iterator(*this, stringTable);
	};
	/// Trivial
	size_t getRecordCount() const { return recordCount;}
	size_t getFieldCount() const { return fieldCount; }
	bool getByID(Record &rec, unsigned int id, size_t field = 0 ) 
	{
		for( Iterator i = begin( ); i!=end( ); ++i )
		{
			if( i->getUInt( field ) == id )
			{
				rec = *i;
				return true;
			}
		}
		return false;
	}
private:
	size_t recordSize;
	size_t recordCount;
	size_t fieldCount;
	size_t stringSize;
	unsigned char *data;
	unsigned char *stringTable;
};

#endif
