static const char* g_Script_singletons_init = R"script(
local DoGetClientConvarValue = CConvars.GetClientConvarValue;
function CConvars::GetClientConvarValue( a, b )
{
	if ( typeof a == "string" )
		return DoGetClientConvarValue( b, a );
	return DoGetClientConvarValue( a, b );
}
)script";
