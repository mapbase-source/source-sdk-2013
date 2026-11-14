//========= Mapbase - https://github.com/mapbase-source/source-sdk-2013 ==================
//
// Purpose: Shared global string library.
//
//=============================================================================

// OBSOLETE: Old Mapbase global strings have been removed.
// Please use ClassMatchesDirect() or FClassnameIsDirect() with a string literal instead.
#define EntIsClass(ent, str) \
	([] { static_assert( sizeof(void*) == 0, "EntIsClass() is no longer used. Replace with:\n\t" #ent "->ClassMatchesDirect( <classname string> )\nOR\n\tFClassnameIsDirect( " #ent ", <classname string> )" ) })
