#include "llc_typeint.h"

#ifndef LLC_CDN_H_23627
#define LLC_CDN_H_23627

nmsp llc
{
#pragma pack(push, 1)
	// Should fit in an u2_t
	struct SContentIdLocals	{ 
		u2_t					Index				: 24;
		u2_t					Block				: 8;
	};

	// Should fit in an u2_t
	struct SContentIdSystem	{ 
		u2_t					Bucket				: 8;
		u2_t					Server				: 12;
		u2_t					System				: 12;
	};

	// Should fit in an u3_t
	struct SContentId {
		::llc::SContentIdLocals		Locals;
		::llc::SContentIdSystem		System;
	};

	// 80 bytes
	struct SSessionStateClient {
		::llc::SContentId			Session		; // server_session
		::llc::SContentId			Person		; // server_session
		::llc::SContentId			Group		; // server_session
		::llc::SContentId			Tenant		; // server_tenant
		::llc::SContentId			Settings	; // server_settings
		::llc::SContentId			Profile		; // server_profile
		::llc::SContentId			Inventory	; // server_inventory
		::llc::SContentId			Lobby		; // server_lobby
		::llc::SContentId			Chatroom	; // server_chatroom
		::llc::SContentId			Playroom	; // server_playroom
	};
#pragma pack(pop)
} // nmsp 

#endif // LLC_CDN_H_23627
