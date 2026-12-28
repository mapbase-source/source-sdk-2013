//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: 
//
// $NoKeywords: $
//
//=============================================================================//
/*

===== item_suit.cpp ========================================================

  handling for the player's suit.
*/

#include "cbase.h"
#include "player.h"
#include "gamerules.h"
#include "items.h"
#ifdef MAPBASE
#include "hl2_player_shared.h"
#include "mapbase/protagonist_system.h"
#endif                

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#define SF_SUIT_SHORTLOGON		0x0001

class CItemSuit : public CItem
{
public:
	DECLARE_CLASS( CItemSuit, CItem );

	void Spawn( void )
	{ 
		Precache( );
		SetModel( "models/items/hevsuit.mdl" );
		BaseClass::Spawn( );
		
		CollisionProp()->UseTriggerBounds( false, 0 );
	}
	void Precache( void )
	{
		PrecacheModel ("models/items/hevsuit.mdl");
	}
	bool MyTouch( CBasePlayer *pPlayer )
	{
		if ( pPlayer->IsSuitEquipped() )
			return FALSE;

		if ( m_spawnflags & SF_SUIT_SHORTLOGON )
			UTIL_EmitSoundSuit(pPlayer->edict(), "!HEV_A0");		// short version of suit logon,
		else
			UTIL_EmitSoundSuit(pPlayer->edict(), "!HEV_AAx");	// long version of suit logon

#ifdef MAPBASE
		pPlayer->EquipSuit(!HasSpawnFlags(SF_SUIT_SHORTLOGON));
#else
		pPlayer->EquipSuit();
#endif
				
		return true;
	}
};

LINK_ENTITY_TO_CLASS(item_suit, CItemSuit);

#ifdef MAPBASE
class CItemSuitCustom : public CItem
{
public:
	DECLARE_CLASS( CItemSuitCustom, CItem );
	CItemSuitCustom() {}

	void Spawn( void );
	void Precache( void );
	bool MyTouch( CBasePlayer *pPlayer );

	string_t	m_iszProtagonistName;
	string_t	m_iszSentence;
	string_t	m_iszShortSentence;

	DECLARE_DATADESC();
};

LINK_ENTITY_TO_CLASS( item_suit_custom, CItemSuitCustom );

BEGIN_DATADESC( CItemSuitCustom )

DEFINE_KEYFIELD( m_iszProtagonistName, FIELD_STRING, "ProtagonistName" ),
DEFINE_KEYFIELD( m_iszSentence, FIELD_STRING, "Sentence" ),
DEFINE_KEYFIELD( m_iszShortSentence, FIELD_STRING, "ShortSentence" ),

END_DATADESC()

void CItemSuitCustom::Spawn( void )
{
	Precache();
	SetModel( DefaultOrCustomModel( "models/items/hevsuit.mdl" ) );
	BaseClass::Spawn();

	CollisionProp()->UseTriggerBounds( false, 0 );
}
void CItemSuitCustom::Precache( void )
{
	PrecacheModel( DefaultOrCustomModel( "models/items/hevsuit.mdl" ) );
}
extern char g_szDefaultProtagonist[MAX_PROTAGONIST_NAME];
bool CItemSuitCustom::MyTouch( CBasePlayer *pPlayer )
{
	CHL2_Player *pHL2Player = dynamic_cast<CHL2_Player *>( UTIL_GetLocalPlayer() );
	const char *pszCurrentProtagonistName = pHL2Player ? pHL2Player->GetProtagonistName() : g_szDefaultProtagonist;
	const char *pszProtagonistName = STRING( m_iszProtagonistName );

	if ( pPlayer->IsSuitEquipped() && FStrEq( pszProtagonistName, pszCurrentProtagonistName ) )
		return FALSE;

	if ( m_spawnflags & SF_SUIT_SHORTLOGON )
		UTIL_EmitSoundSuit( pPlayer->edict(), STRING( m_iszShortSentence ) );		// short version of suit logon,
	else
		UTIL_EmitSoundSuit( pPlayer->edict(), STRING( m_iszSentence ) );	// long version of suit logon

	pHL2Player->SetProtagonist( pszProtagonistName );
	pPlayer->EquipSuit( !HasSpawnFlags( SF_SUIT_SHORTLOGON ) );

	return true;
}
#endif
