#ifdef GAME_DLL
static const char* g_Script_singletons_init = R"script(
local DoGetClientConvarValue = CConvars.GetClientConvarValue;
function CConvars::GetClientConvarValue( a, b )
{
    // Support both Mapbase's (int, string) and TF2's (string, int) signatures
	if ( typeof a == "string" )
		return DoGetClientConvarValue( b, a );
	return DoGetClientConvarValue( a, b );
}
)script";
#endif
