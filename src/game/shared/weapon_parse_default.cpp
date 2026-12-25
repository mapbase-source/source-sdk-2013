//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: 
//
//=============================================================================//

#include "cbase.h"
#include "weapon_parse.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

// Mapbase adds a custom weapon parse for HL2, but we can't selectively exclude this file
// without having to force all mods to change their VPCs, so we have to do it this way for now...
#if !defined(HL2_DLL) && !defined(HL2_CLIENT_DLL)

// Default implementation for games that don't add custom data to the weapon scripts.
FileWeaponInfo_t* CreateWeaponInfo()
{
	return new FileWeaponInfo_t;
}

#endif


