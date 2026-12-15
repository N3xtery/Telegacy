/*
Copyright © 2026 N3xtery

This file is part of Telegacy.

Telegacy is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

Telegacy is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with Telegacy. If not, see <https://www.gnu.org/licenses/>. 
*/

#include <telegacy.h>

static int inputpeer_offset(BYTE* unenc_response);

static int inputmedia_offset(BYTE* buf) {
	int cons = read_le(buf, 4);
	if (cons == TL_INPUT_MEDIA_EMPTY) return 4;
	if (cons == TL_INPUT_MEDIA_WEB_PAGE) return 8 + tlstr_len(buf + 8, true);
	return 0;
}

static int draftmessage_offset(BYTE* buf) {
	int cons = read_le(buf, 4);
	if (cons == TL_DRAFT_MESSAGE_EMPTY) {
		int flags = read_le(buf + 4, 4);
		return 8 + ((flags & 1) ? 4 : 0);
	}
	if (cons != TL_DRAFT_MESSAGE) return 0;
	int flags = read_le(buf + 4, 4);
	int offset = 8;
	if (flags & (1 << 4)) {
		int rcons = read_le(buf + offset, 4);
		offset += 4;
		if (rcons == TL_INPUT_REPLY_TO_MSG) {
			int rflags = read_le(buf + offset, 4);
			offset += 8;
			if (rflags & (1 << 0)) offset += 4;
			if (rflags & (1 << 1)) offset += inputpeer_offset(buf + offset);
			if (rflags & (1 << 2)) offset += tlstr_len(buf + offset, true);
			if (rflags & (1 << 3)) {
				int qcount = read_le(buf + offset + 4, 4);
				offset += 8;
				for (int k = 0; k < qcount; k++) offset += msgent_offset(buf + offset, NULL);
			}
			if (rflags & (1 << 4)) offset += 4;
			if (rflags & (1 << 5)) offset += inputpeer_offset(buf + offset);
			if (rflags & (1 << 6)) offset += 4;
			if (rflags & (1 << 7)) offset += tlstr_len(buf + offset, true);
		} else if (rcons == TL_INPUT_REPLY_TO_STORY)
			offset += inputpeer_offset(buf + offset) + 4;
		else if (rcons == TL_INPUT_REPLY_TO_MONOFORUM)
			offset += inputpeer_offset(buf + offset);
		else return 0;
	}
	offset += tlstr_len(buf + offset, true);
	if (flags & (1 << 3)) {
		int ecount = read_le(buf + offset + 4, 4);
		offset += 8;
		for (int k = 0; k < ecount; k++) offset += msgent_offset(buf + offset, NULL);
	}
	if (flags & (1 << 5)) {
		int mlen = inputmedia_offset(buf + offset);
		if (!mlen) return 0;
		offset += mlen;
	}
	offset += 4;
	if (flags & (1 << 7)) offset += 8;
	if (flags & (1 << 8)) {
		if (read_le(buf + offset, 4) != TL_SUGGESTED_POST) return 0;
		int sflags = read_le(buf + offset + 4, 4);
		offset += 8;
		if (sflags & (1 << 3)) {
			int price_cons = read_le(buf + offset, 4);
			if (price_cons == TL_STARS_AMOUNT) offset += 16;
			else if (price_cons == TL_STARS_TON_AMOUNT) offset += 12;
			else return 0;
		}
		if (sflags & (1 << 0)) offset += 4;
	}
	return offset;
}

int forumtopic_offset(BYTE* unenc_response, ForumTopic* topic) {
	int cons = read_le(unenc_response, 4);
	int offset = 4;
	if (cons == TL_FORUM_TOPIC_DELETED) {
		if (topic) topic->id = read_le(unenc_response + offset, 4);
		return offset + 4;
	}
	if (cons != TL_FORUM_TOPIC) return 0;
	int flags = read_le(unenc_response + offset, 4);
	offset += 24;
	offset += tlstr_len(unenc_response + offset, true);
	if (topic) {
		topic->id = read_le(unenc_response + 8, 4);
		topic->title = read_string(unenc_response + 28, NULL);
		topic->closed = (flags & (1 << 2)) != 0;
		topic->icon_color = read_le(unenc_response + offset, 4);
		if (flags & (1 << 0)) {
			topic->icon_emoji_id = read_le(unenc_response + offset + 4, 8);
			offset += 8;
		} else topic->icon_emoji_id = 0;
		if (!(flags & (1 << 5))) {
			topic->pinned = (flags & (1 << 3)) != 0;
			topic->hidden = (flags & (1 << 6)) != 0;
			topic->title_missing = (flags & (1 << 7)) != 0;
			topic->top_message = read_le(unenc_response + offset + 4, 4);
			topic->read_inbox_max_id = read_le(unenc_response + offset + 8, 4);
			topic->unread_count = read_le(unenc_response + offset + 16, 4);
			topic->unread_mentions_count = read_le(unenc_response + offset + 20, 4);
			topic->unread_reactions_count = read_le(unenc_response + offset + 24, 4);
		}
	} else if (flags & (1 << 0)) offset += 8;
	offset += 44;
	offset += peernotifyset_offset(unenc_response + offset);
	if (flags & (1 << 4)) {
		int draft_len = draftmessage_offset(unenc_response + offset);
		if (!draft_len) {
			if (topic && topic->title) { free(topic->title); topic->title = NULL; }
			return 0;
		}
		offset += draft_len;
	}
	return offset;
}

int msgfwd_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int flags_msgfwd = read_le(unenc_response + offset_msg + 4, 4);
	offset_msg += 8;
	if (flags_msgfwd & (1 << 0)) offset_msg += 12;
	if (flags_msgfwd & (1 << 5)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	offset_msg += 4;
	if (flags_msgfwd & (1 << 2)) offset_msg += 4;
	if (flags_msgfwd & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	if (flags_msgfwd & (1 << 4)) offset_msg += 16;
	if (flags_msgfwd & (1 << 8)) offset_msg += 12;
	if (flags_msgfwd & (1 << 9)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	if (flags_msgfwd & (1 << 10)) offset_msg += 4;
	if (flags_msgfwd & (1 << 6)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	return offset_msg;
}

int inputstickerset_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int sticker_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (sticker_cons) {
	case TL_INPUT_STICKER_SET_ID:
		offset_msg += 16;
		break;
	case TL_INPUT_STICKER_SET_SHORT_NAME:
	case TL_INPUT_STICKER_SET_DICE:
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	return offset_msg;
}

int photo_video_size_offset(BYTE* unenc_response, bool photo, bool photo_vec, bool video) {
	int offset_msg = 0;
	if (photo) {
		int count = 1;
		if (photo_vec) {
			count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
		}
		for (int j = 0; j < count; j++) {
			int photosize_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			switch (photosize_cons) {
			case TL_PHOTO_SIZE:
				offset_msg += 12;
				break;
			case TL_PHOTO_CACHED_SIZE:
				offset_msg += 8;
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				break;
			case TL_PHOTO_STRIPPED_SIZE:
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				break;
			case TL_PHOTO_SIZE_PROGRESSIVE:
				offset_msg += 12;
				offset_msg += read_le(unenc_response + offset_msg, 4) * 4 + 4;
				break;
			case TL_PHOTO_PATH_SIZE:
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				break;
			}
		}
	}
	if (video) {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int j = 0; j < count; j++) {
			int videosize_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			switch (videosize_cons) {
			case TL_VIDEO_SIZE: {
				int flags_videosize = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				offset_msg += 12;
				if (flags_videosize & (1 << 0)) offset_msg += 8;
				break;
			}
			case TL_VIDEO_SIZE_EMOJI_MARKUP:
				offset_msg += 12;
				offset_msg += read_le(unenc_response + offset_msg, 4) * 4 + 4;
				break;
			case TL_VIDEO_SIZE_STICKER_MARKUP:
				offset_msg += inputstickerset_offset(unenc_response + offset_msg);
				offset_msg += 12;
				offset_msg += read_le(unenc_response + offset_msg, 4) * 4 + 4;
				break;
			}
		}
	}
	return offset_msg;
}

int docatt_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int docatt_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (docatt_cons) {
	case TL_ATT_IMAGE_SIZE:
		offset_msg += 8;
		break;
	case TL_ATT_STICKER: {
		int flags_docattstick = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += inputstickerset_offset(unenc_response + offset_msg);
		if (flags_docattstick & (1 << 0)) offset_msg += 32;
		break;
	}
	case TL_ATT_VIDEO: {
		int flags_docattvid = read_le(unenc_response + offset_msg, 4);
		offset_msg += 20;
		if (flags_docattvid & (1 << 2)) offset_msg += 4;
		if (flags_docattvid & (1 << 4)) offset_msg += 8;
		if (flags_docattvid & (1 << 5)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	case TL_ATT_AUDIO: {
		int flags_docattaud = read_le(unenc_response + offset_msg, 4);
		offset_msg += 8;
		if (flags_docattaud & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_docattaud & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_docattaud & (1 << 2)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	case TL_ATT_FILENAME:
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	case TL_ATT_CUSTOM_EMOJI:
		offset_msg += 4;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += inputstickerset_offset(unenc_response + offset_msg);
		break;
	}
	return offset_msg;
}

int doc_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int doc_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (doc_cons == TL_DOCUMENT_EMPTY) offset_msg += 8;
	else {
		int flags_doc = read_le(unenc_response + offset_msg, 4);
		offset_msg += 20;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 8;
		offset_msg += photo_video_size_offset(unenc_response + offset_msg, (flags_doc & (1 << 0)) ? true : false, true, (flags_doc & (1 << 1)) ? true : false);
		offset_msg += 4;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int j = 0; j < count; j++) offset_msg += docatt_offset(unenc_response + offset_msg);
	}
	return offset_msg;
}

int photo_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	if (read_le(unenc_response + offset_msg, 4) == TL_PHOTO_EMPTY)
		offset_msg += 12;
	else {
		int flags_photo = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 24;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
		offset_msg += photo_video_size_offset(unenc_response + offset_msg, true, true, (flags_photo & (1 << 1)) ? true : false);
		offset_msg += 4;
	}
	return offset_msg;
}

int richtext_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int richtext_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (richtext_cons) {
	case TL_TEXT_EMPTY:
		break;
	case TL_TEXT_PLAIN:
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	case TL_TEXT_URL:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 8;
		break;
	case TL_TEXT_EMAIL:
	case TL_TEXT_PHONE:
	case TL_TEXT_ANCHOR:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	case TL_TEXT_CONCAT: {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += richtext_offset(unenc_response + offset_msg);
		break;
	}
	case TL_TEXT_IMAGE:
		offset_msg += 16;
		break;
	default:
		offset_msg += richtext_offset(unenc_response + offset_msg);
	}
	return offset_msg;
}

int pagecaption_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	offset_msg += 4;
	offset_msg += richtext_offset(unenc_response + offset_msg);
	offset_msg += richtext_offset(unenc_response + offset_msg);
	return offset_msg;
}

static int inputpeer_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int inputpeer_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (inputpeer_cons) {
	case TL_INPUT_PEER_CHAT:
		offset_msg += 8;
		break;
	case TL_INPUT_PEER_USER:
	case TL_INPUT_PEER_CHANNEL:
		offset_msg += 16;
		break;
	case TL_INPUT_PEER_USER_FROM_MESSAGE:
	case TL_INPUT_PEER_CHANNEL_FROM_MESSAGE:
		offset_msg += inputpeer_offset(unenc_response + offset_msg);
		offset_msg += 12;
		break;
	}
	return offset_msg;
}

int chatphoto_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int chatphoto_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (chatphoto_cons == TL_CHAT_PHOTO || chatphoto_cons == TL_USER_PROFILE_PHOTO) {
		int flags_chatphoto = read_le(unenc_response + offset_msg, 4);
		offset_msg += 12;
		if (flags_chatphoto & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
	}
	return offset_msg;
}

int geo_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int geo_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (geo_cons == TL_GEO_POINT) {
		int flags_geo = read_le(unenc_response + offset_msg, 4);
		offset_msg += 28;
		if (flags_geo & (1 << 0)) offset_msg += 4;
	}
	return offset_msg;
}

int inputchannel_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int inputchannel_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (inputchannel_cons == TL_INPUT_CHANNEL) offset_msg += 16;
	else if (inputchannel_cons == TL_INPUT_CHANNEL_FROM_MESSAGE) {
		offset_msg += inputpeer_offset(unenc_response + offset_msg);
		offset_msg += 12;
	}
	return offset_msg;
}

int pageblock_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int pageblock_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (pageblock_cons) {
	case TL_PAGE_BLOCK_UNSUPPORTED:
	case TL_PAGE_BLOCK_DIVIDER:
		break;
	case TL_PAGE_BLOCK_AUTHOR_DATE:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		offset_msg += 4;
		break;
	case TL_PAGE_BLOCK_PREFORMATTED:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	case TL_PAGE_BLOCK_ANCHOR:
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	case TL_PAGE_BLOCK_LIST: {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int pageblock_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			if (pageblock_cons == TL_PAGE_LIST_ITEM_TEXT) offset_msg += richtext_offset(unenc_response + offset_msg);
			else {
				int count2 = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int j = 0; j < count2; j++) {
					int step = pageblock_offset(unenc_response + offset_msg);
					if (!step) return 0;
					offset_msg += step;
				}
			}
		}
		break;
	}
	case TL_PAGE_BLOCK_BLOCKQUOTE:
	case TL_PAGE_BLOCK_PULLQUOTE:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		offset_msg += richtext_offset(unenc_response + offset_msg);
		break;
	case TL_PAGE_BLOCK_PHOTO: {
		int flags = read_le(unenc_response + offset_msg, 4);
		offset_msg += 12;
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		if (flags & (1 << 0)) {
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 8;
		}
		break;
	}
	case TL_PAGE_BLOCK_VIDEO:
		offset_msg += 12;
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	case TL_PAGE_BLOCK_COVER: {
		int step = pageblock_offset(unenc_response + offset_msg);
		if (!step) return 0;
		offset_msg += step;
		break;
	}
	case TL_PAGE_BLOCK_EMBED: {
		int flags = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags & (1 << 2)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags & (1 << 4)) offset_msg += 8;
		if (flags & (1 << 5)) offset_msg += 8;
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	}
	case TL_PAGE_BLOCK_EMBED_POST: {
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 16;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int step = pageblock_offset(unenc_response + offset_msg);
			if (!step) return 0;
			offset_msg += step;
		}
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	}
	case TL_PAGE_BLOCK_COLLAGE:
	case TL_PAGE_BLOCK_SLIDESHOW: {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int step = pageblock_offset(unenc_response + offset_msg);
			if (!step) return 0;
			offset_msg += step;
		}
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	}
	case TL_PAGE_BLOCK_CHANNEL: {
		int chat_cons = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		switch (chat_cons) {
		case TL_CHAT_EMPTY:
			offset_msg += 8;
			break;
		case TL_CHAT: {
			int flags = read_le(unenc_response + offset_msg, 4);
			offset_msg += 12;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += chatphoto_offset(unenc_response + offset_msg);
			offset_msg += 12;
			if (flags & (1 << 6)) offset_msg += inputchannel_offset(unenc_response + offset_msg);
			if (flags & (1 << 14)) offset_msg += 8;
			if (flags & (1 << 18)) offset_msg += 12;
			break;
		}
		case TL_CHAT_FORBIDDEN:
			offset_msg += 8;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			break;
		case TL_CHANNEL: {
			int flags = read_le(unenc_response + offset_msg, 4);
			int flags2 = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 16;
			if (flags & (1 << 13)) offset_msg += 8;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags & (1 << 6)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += chatphoto_offset(unenc_response + offset_msg);
			offset_msg += 4;
			if (flags & (1 << 9)) {
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int i = 0; i < count; i++) {
					offset_msg += 4;
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
				}
			}
			if (flags & (1 << 14)) offset_msg += 8;
			if (flags & (1 << 15)) offset_msg += 12;
			if (flags & (1 << 18)) offset_msg += 12;
			if (flags & (1 << 17)) offset_msg += 4;
			if (flags2 & (1 << 0)) {
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int i = 0; i < count; i++) {
					offset_msg += 8;
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
				}
			}
			if (flags2 & (1 << 4)) {
				if (read_le(unenc_response + offset_msg, 4) != TL_RECENT_STORY) return 0;
				int story_flags = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				if (story_flags & (1 << 1)) offset_msg += 4;
			}
			int peercolor_count = 0;
			if (flags2 & (1 << 7)) peercolor_count++;
			if (flags2 & (1 << 8)) peercolor_count++;
			for (int i = 0; i < peercolor_count; i++) {
				int color_cons = read_le(unenc_response + offset_msg, 4);
				int flags_peercolor = read_le(unenc_response + offset_msg + 4, 4);
				if (color_cons == TL_PEER_COLOR) {
					offset_msg += 8;
					if (flags_peercolor & (1 << 0)) offset_msg += 4;
					if (flags_peercolor & (1 << 1)) offset_msg += 8;
				} else if (color_cons == TL_PEER_COLOR_COLLECTIBLE) {
					offset_msg += 36;
					if (read_le(unenc_response + offset_msg, 4) != TL_VECTOR) return 0;
					int count = read_le(unenc_response + offset_msg + 4, 4);
					offset_msg += 8 + count * 4;
					if (flags_peercolor & (1 << 0)) offset_msg += 4;
					if (flags_peercolor & (1 << 1)) {
						if (read_le(unenc_response + offset_msg, 4) != TL_VECTOR) return 0;
						count = read_le(unenc_response + offset_msg + 4, 4);
						offset_msg += 8 + count * 4;
					}
				} else return 0;
			}
			if (flags2 & (1 << 9)) {
				int emoji_cons = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				if (emoji_cons == TL_EMOJI_STATUS) {
					int flags_em = read_le(unenc_response + offset_msg, 4);
					offset_msg += 12; // flags (4) + document_id (8)
					if (flags_em & (1 << 0)) offset_msg += 4; // until:int
				} else if (emoji_cons == TL_EMOJI_STATUS_EMPTY) {
					// empty
				} else if (emoji_cons == TL_EMOJI_STATUS_COLLECTIBLE) {
					int flags_em = read_le(unenc_response + offset_msg, 4);
					offset_msg += 20; // flags, collectible_id, document_id
					offset_msg += tlstr_len(unenc_response + offset_msg, true); // title
					offset_msg += tlstr_len(unenc_response + offset_msg, true); // slug
					offset_msg += 24; // pattern_document_id and four colors
					if (flags_em & (1 << 0)) offset_msg += 4;
				} else return 0;
			}
			if (flags2 & (1 << 10)) offset_msg += 4;
			if (flags2 & (1 << 11)) offset_msg += 4;
			if (flags2 & (1 << 13)) offset_msg += 8;
			if (flags2 & (1 << 14)) offset_msg += 8;
			if (flags2 & (1 << 18)) offset_msg += 8;
			break;
		}
		case TL_CHANNEL_FORBIDDEN: {
			int flags = read_le(unenc_response + offset_msg, 4);
			offset_msg += 20;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags & (1 << 16)) offset_msg += 4;
			break;
		}
		}
		break;
	}
	case TL_PAGE_BLOCK_AUDIO:
		offset_msg += 8;
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	case TL_PAGE_BLOCK_TABLE: {
		offset_msg += 4;
		offset_msg += richtext_offset(unenc_response + offset_msg);
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			offset_msg += 4;
			int count2 = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int j = 0; j < count2; j++) {
				offset_msg += 4;
				int flags = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				if (flags & (1 << 7)) offset_msg += richtext_offset(unenc_response + offset_msg);
				if (flags & (1 << 1)) offset_msg += 4;
				if (flags & (1 << 2)) offset_msg += 4;
			}
		}
		break;
	}
	case TL_PAGE_BLOCK_ORDERED_LIST: {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int list_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (list_cons == TL_PAGE_LIST_ORDERED_ITEM_TEXT) offset_msg += richtext_offset(unenc_response + offset_msg);
			else {
				int count2 = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int j = 0; j < count2; j++) {
					int step = pageblock_offset(unenc_response + offset_msg);
					if (!step) return 0;
					offset_msg += step;
				}
			}
		}
		break;
	}
	case TL_PAGE_BLOCK_DETAILS: {
		offset_msg += 4;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int step = pageblock_offset(unenc_response + offset_msg);
			if (!step) return 0;
			offset_msg += step;
		}
		offset_msg += richtext_offset(unenc_response + offset_msg);
		break;
	}
	case TL_PAGE_BLOCK_RELATED_ARTICLES: {
		offset_msg += richtext_offset(unenc_response + offset_msg);
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++)	{
			offset_msg += 4;
			int flags = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 8;
			if (flags & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags & (1 << 2)) offset_msg += 8;
			if (flags & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags & (1 << 4)) offset_msg += 4;
		}
		break;
	}
	case TL_PAGE_BLOCK_MAP:
		offset_msg += geo_offset(unenc_response + offset_msg);
		offset_msg += 12;
		offset_msg += pagecaption_offset(unenc_response + offset_msg);
		break;
	default:
		offset_msg += richtext_offset(unenc_response + offset_msg);
		break;
	}
	return offset_msg;
}

int wallset_offset(BYTE* unenc_response) {
	int offset_msg = 4;
	int flags_wallset = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (flags_wallset & (1 << 0)) offset_msg += 4;
	if (flags_wallset & (1 << 4)) offset_msg += 4;
	if (flags_wallset & (1 << 5)) offset_msg += 4;
	if (flags_wallset & (1 << 6)) offset_msg += 4;
	if (flags_wallset & (1 << 3)) offset_msg += 4;
	if (flags_wallset & (1 << 4)) offset_msg += 4;
	if (flags_wallset & (1 << 7)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	return offset_msg;
}

int medareacoords_offset(BYTE* unenc_response) {
	int offset_msg = 4;
	int flags = read_le(unenc_response + offset_msg, 4);
	offset_msg += 40;
	if (flags & (1 << 0)) offset_msg += 8;
	return offset_msg;
}

int reaction_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int reaction_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (reaction_cons == TL_REACTION_EMOJI) offset_msg += tlstr_len(unenc_response + offset_msg, true);
	else if (reaction_cons == TL_REACTION_CUSTOM_EMOJI) offset_msg += 8;
	return offset_msg;
}

int msgextmed_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int msgextmed_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (msgextmed_cons == TL_MSG_EXTENDED_MEDIA_PREVIEW) {
		int flags = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 0)) offset_msg += 8;
		if (flags & (1 << 1)) offset_msg += photo_video_size_offset(unenc_response + offset_msg, true, false, false);
		if (flags & (1 << 2)) offset_msg += 4;
	} else {
		offset_msg += messagemedia_offset(unenc_response + offset_msg);
	}
	return offset_msg;
}

int inputuser_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int inputuser_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (inputuser_cons == TL_INPUT_USER) offset_msg += 16;
	else if (inputuser_cons == TL_INPUT_USER_FROM_MESSAGE) {
		offset_msg += inputpeer_offset(unenc_response + offset_msg);
		offset_msg += 12;
	}
	return offset_msg;
}

int msgent_offset(BYTE* unenc_response, std::vector<int>* format_vecs) {
	int offset_msg = 0;
	int msgent_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (msgent_cons) {
	case TL_ENTITY_MENTION_NAME:
		offset_msg += 16;
		break;
	case TL_ENTITY_INPUT_MENTION_NAME: {
		offset_msg += 8;
		offset_msg += inputuser_offset(unenc_response + offset_msg);
		break;
	}
	case TL_ENTITY_BOLD:
	case TL_ENTITY_ITALIC:
	case TL_ENTITY_UNDERLINE:
	case TL_ENTITY_STRIKE:
	case TL_ENTITY_BLOCKQUOTE:
	case TL_ENTITY_CODE:
	case TL_ENTITY_SPOILER:
	case TL_ENTITY_URL:
	case TL_ENTITY_TEXT_URL:
	case TL_ENTITY_PRE:
	case TL_ENTITY_CUSTOM_EMOJI: {
		if (msgent_cons == TL_ENTITY_BLOCKQUOTE) offset_msg += 4;
		int format_start = read_le(unenc_response + offset_msg, 4);
		int format_length = read_le(unenc_response + offset_msg + 4, 4);
		int index = 0;
		if (msgent_cons == TL_ENTITY_ITALIC) index = 1;
		else if (msgent_cons == TL_ENTITY_UNDERLINE) index = 2;
		else if (msgent_cons == TL_ENTITY_STRIKE) index = 3;
		else if (msgent_cons == TL_ENTITY_BLOCKQUOTE) index = 4;
		else if (msgent_cons == TL_ENTITY_CODE) index = 5;
		else if (msgent_cons == TL_ENTITY_PRE) {
			index = 5;
			offset_msg += tlstr_len(unenc_response + offset_msg + 8, true);
		} else if (msgent_cons == TL_ENTITY_SPOILER) index = 6;
		else if (msgent_cons == TL_ENTITY_URL) index = 7;
		else if (msgent_cons == TL_ENTITY_TEXT_URL) {
			if (format_vecs) {
				index = 8;
				wchar_t* url = read_string(unenc_response + offset_msg + 8, NULL);
				TEXTRANGE tr;
				tr.lpstrText = url;
				tr.chrg.cpMin = -1;
				links.push_back(tr);
			}
			offset_msg += tlstr_len(unenc_response + offset_msg + 8, true);
		}
		if (msgent_cons == TL_ENTITY_CUSTOM_EMOJI) {
			if (format_vecs) {
				format_vecs[9].push_back(format_start);
				format_vecs[9].push_back(format_length);
				int id_1 = read_le(unenc_response + offset_msg + 8, 4);
				int id_2 = read_le(unenc_response + offset_msg + 12, 4);
				format_vecs[9].push_back(id_1);
				format_vecs[9].push_back(id_2);
			}
			offset_msg += 8;
		}
		else if (format_vecs) {
			format_vecs[index].push_back(format_start);
			format_vecs[index].push_back(format_start + format_length);
		}
		offset_msg += 8;
		break;
	}
	default:
		offset_msg += 8;
		break;
	}
	return offset_msg;
}

int textwithent_offset(BYTE* unenc_response) {
	int offset_msg = 4;
	offset_msg += tlstr_len(unenc_response + offset_msg, true);
	int count = read_le(unenc_response + offset_msg + 4, 4);
	offset_msg += 8;
	for (int i = 0; i < count; i++) offset_msg += msgent_offset(unenc_response + offset_msg, NULL);
	return offset_msg;
}

int story_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int story_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (story_cons == TL_STORY_ITEM_DELETED) offset_msg += 4;
	else if (story_cons == TL_STORY_ITEM_SKIPPED) offset_msg += 16;
	else {
		int flags_story = read_le(unenc_response + offset_msg, 4);
		offset_msg += 12;
		if (flags_story & (1 << 18)) offset_msg += 12;
		if (flags_story & (1 << 17)) {
			offset_msg += 4;
			int flags_storyfwd = read_le(unenc_response + offset_msg, 4);
			if (flags_storyfwd & (1 << 0)) offset_msg += 12;
			if (flags_storyfwd & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_storyfwd & (1 << 2)) offset_msg += 4;
		}
		offset_msg += 4;
		if (flags_story & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_story & (1 << 1)) {
			int count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int k = 0; k < count; k++) msgent_offset(unenc_response + offset_msg, NULL);
		}
		offset_msg += messagemedia_offset(unenc_response + offset_msg);
		if (flags_story & (1 << 14)) {
			int count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int k = 0; k < count; k++) {
				int msgarea_cons = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				switch (msgarea_cons) {
				case TL_MEDIA_AREA_VENUE: {
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += geo_offset(unenc_response + offset_msg);
					for (int l = 0; l < 5; l++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
					break;
				}
				case TL_INPUT_MEDIA_AREA_VENUE:
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += 8;
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
					break;
				case TL_MEDIA_AREA_GEO_POINT: {
					int flags_medareageo = read_le(unenc_response + offset_msg, 4);
					offset_msg += 4;
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += geo_offset(unenc_response + offset_msg);
					if (flags_medareageo & (1 << 0)) {
						offset_msg += 4;
						int flags_geoadd = read_le(unenc_response + offset_msg, 4);
						offset_msg += tlstr_len(unenc_response + offset_msg, true);
						if (flags_geoadd & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
						if (flags_geoadd & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
						if (flags_geoadd & (1 << 2)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
					}
					break;
				}
				case TL_MEDIA_AREA_SUGGESTED_REACTION:
					offset_msg += 4;
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += reaction_offset(unenc_response + offset_msg);
					break;
				case TL_MEDIA_AREA_CHANNEL_POST:
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += 12;
					break;
				case TL_INPUT_MEDIA_AREA_CHANNEL_POST:
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += inputchannel_offset(unenc_response + offset_msg);
					offset_msg += 4;
					break;
				case TL_MEDIA_AREA_URL:
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
					break;
				case TL_MEDIA_AREA_WEATHER:
					offset_msg += medareacoords_offset(unenc_response + offset_msg);
					offset_msg += tlstr_len(unenc_response + offset_msg, true);
					offset_msg += 12;
					break;
				}
			}
		}
		if (flags_story & (1 << 2)) {
			int count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int k = 0; k < count; k++) {
				int prvrule_cons = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				switch (prvrule_cons) {
				case TL_PRIVACY_ALLOW_USERS:
				case TL_PRIVACY_DISALLOW_USERS:
				case TL_PRIVACY_ALLOW_CHAT_PARTICIPANTS:
				case TL_PRIVACY_DISALLOW_CHAT_PARTICIPANTS: {
					int count2 = read_le(unenc_response + offset_msg + 4, 4);
					offset_msg += 8;
					for (int l = 0; l < count2; l++) offset_msg += 8;
				}
				}

			}
		}
		if (flags_story & (1 << 3)) {
			offset_msg += 4;
			int flags_storyviews = read_le(unenc_response + offset_msg, 4);
			offset_msg += 8;
			if (flags_storyviews & (1 << 2)) offset_msg += 4;
			if (flags_storyviews & (1 << 3)) {
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int k = 0; k < count; k++) {
					offset_msg += 4;
					int flags_reactcount = read_le(unenc_response + offset_msg, 4);
					offset_msg += 4;
					if (flags_reactcount & (1 << 0)) offset_msg += 4;
					offset_msg += reaction_offset(unenc_response + offset_msg);
					offset_msg += 4;
				}
			}
			if (flags_storyviews & (1 << 4)) offset_msg += 4;
			if (flags_storyviews & (1 << 0)) {
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int k = 0; k < count; k++) offset_msg += 8;
			}
		}
		if (flags_story & (1 << 15)) offset_msg += reaction_offset(unenc_response + offset_msg);
	}
	return offset_msg;
}

int messagemedia_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int msgmed_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (msgmed_cons) {
	case TL_MEDIA_PHOTO: {
		int flags_medphoto = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags_medphoto & (1 << 0)) offset_msg += photo_offset(unenc_response + offset_msg);
		if (flags_medphoto & (1 << 2)) offset_msg += 4;
		if (flags_medphoto & (1 << 4)) offset_msg += doc_offset(unenc_response + offset_msg);
		break;
	}
	case TL_MEDIA_GEO: {
		offset_msg += geo_offset(unenc_response + offset_msg);
		break;
	}
	case TL_MEDIA_CONTACT: {
		for (int j = 0; j < 4; j++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 8;
		break;
	}
	case TL_MEDIA_DOCUMENT: {
		int flags_doc1 = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags_doc1 & (1 << 0)) offset_msg += doc_offset(unenc_response + offset_msg);
		if (flags_doc1 & (1 << 5)) {
			int count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int j = 0; j < count; j++) offset_msg += doc_offset(unenc_response + offset_msg);
		}
		if (flags_doc1 & (1 << 9)) offset_msg += photo_offset(unenc_response + offset_msg);
		if (flags_doc1 & (1 << 10)) offset_msg += 4;
		if (flags_doc1 & (1 << 2)) offset_msg += 4;
		break;
	}
	case TL_MEDIA_WEB_PAGE: {
		offset_msg += 4;
		int web_cons = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		int flags_web = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		switch (web_cons) {
		case TL_WEB_PAGE_EMPTY:
			offset_msg += 8;
			if (flags_web & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			break;
		case TL_WEB_PAGE_PENDING:
			offset_msg += 8;
			if (flags_web & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 4;
			break;
		case TL_WEB_PAGE: {
			offset_msg += 8;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 4;
			if (flags_web & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 2)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 4)) offset_msg += photo_offset(unenc_response + offset_msg);
			if (flags_web & (1 << 5)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 5)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 6)) offset_msg += 4;
			if (flags_web & (1 << 6)) offset_msg += 4;
			if (flags_web & (1 << 7)) offset_msg += 4;
			if (flags_web & (1 << 8)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_web & (1 << 9)) offset_msg += doc_offset(unenc_response + offset_msg);
			if (flags_web & (1 << 10)) {
				int flags_page = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				int j;
				for (j = 0; j < count; j++) {
					int step = pageblock_offset(unenc_response + offset_msg);
					if (!step) return 0;
					offset_msg += step;
				}
				count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (j = 0; j < count; j++) offset_msg += photo_offset(unenc_response + offset_msg);
				count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (j = 0; j < count; j++) offset_msg += doc_offset(unenc_response + offset_msg);
				if (flags_page & (1 << 3)) offset_msg += 4;
			}
			if (flags_web & (1 << 12)) {
				int count = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int j = 0; j < count; j++) {
					int webatt_cons = read_le(unenc_response + offset_msg, 4);
					offset_msg += 4;
					switch (webatt_cons) {
					case TL_WEB_PAGE_ATT_THEME: {
						int flags_webatt = read_le(unenc_response + offset_msg, 4);
						offset_msg += 4;
						if (flags_webatt & (1 << 0)) {
							int count2 = read_le(unenc_response + offset_msg + 4, 4);
							offset_msg += 8;
							for (int k = 0; k < count2; k++) offset_msg += doc_offset(unenc_response + offset_msg);
						}
						if (flags_webatt & (1 << 1)) {
							offset_msg += 4;
							int flags_theme = read_le(unenc_response + offset_msg, 4);
							offset_msg += 12;
							if (flags_theme & (1 << 3)) offset_msg += 4;
							if (flags_theme & (1 << 0)) {
								int count2 = read_le(unenc_response + offset_msg + 4, 4);
								offset_msg += 8;
								for (int k = 0; k < count2; k++) offset_msg += 4;
							}
							if (flags_theme & (1 << 1)) offset_msg += wallpaper_offset(unenc_response + offset_msg);
						}
						break;
					}
					case TL_WEB_PAGE_ATT_STORY: {
						int flags_webatt = read_le(unenc_response + offset_msg, 4);
						offset_msg += 20;
						if (flags_webatt & (1 << 0)) offset_msg += story_offset(unenc_response + offset_msg);
						break;
					}
					case TL_WEB_PAGE_ATT_STICKER_SET: {
						offset_msg += 4;
						int count = read_le(unenc_response + offset_msg + 4, 4);
						offset_msg += 8;
						for (int k = 0; k < count; k++) offset_msg += doc_offset(unenc_response + offset_msg);
						break;
					}
					}
				}
			}
			break;
		}
		case TL_WEB_PAGE_NOT_MODIFIED: {
			int flags_web = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			if (flags_web & (1 << 0)) offset_msg += 4;
			break;
		}
		}
		break;
	}
	case TL_MEDIA_VENUE: {
		offset_msg += geo_offset(unenc_response + offset_msg);
		for (int i = 0; i < 5; i++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	case TL_MEDIA_GAME: {
		offset_msg += 4;
		int flags_game = read_le(unenc_response + offset_msg, 4);
		offset_msg += 20;
		for (int i = 0; i < 3; i++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += photo_offset(unenc_response + offset_msg);
		if (flags_game & (1 << 0)) offset_msg += doc_offset(unenc_response + offset_msg);
		break;
	}
	case TL_MEDIA_INVOICE: {
		int flags_invoice = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		for (int i = 0; i < 2; i++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_invoice & (1 << 0)) {
			int webdoc_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += (webdoc_cons == TL_WEB_DOCUMENT) ? 12 : 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			int count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) offset_msg += docatt_offset(unenc_response + offset_msg);
		}
		if (flags_invoice & (1 << 2)) offset_msg += 4;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 8;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_invoice & (1 << 4)) offset_msg += msgextmed_offset(unenc_response + offset_msg);
		break;
	}
	case TL_MEDIA_GEO_LIVE: {
		int flags_geolive = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		offset_msg += geo_offset(unenc_response + offset_msg);
		if (flags_geolive & (1 << 0)) offset_msg += 4;
		offset_msg += 4;
		if (flags_geolive & (1 << 1)) offset_msg += 4;
		break;
	}
	case TL_MEDIA_POLL: {
		int flags_medpoll = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		int poll_cons = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		offset_msg += 8;
		int flags_poll = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		offset_msg += textwithent_offset(unenc_response + offset_msg);
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int pa_cons = read_le(unenc_response + offset_msg, 4);
			offset_msg += 4;
			int pa_flags = 0;
			if (pa_cons == TL_POLL_ANSWER) {
				pa_flags = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
			}
			offset_msg += textwithent_offset(unenc_response + offset_msg);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (pa_cons == TL_POLL_ANSWER) {
				if (pa_flags & (1 << 0)) offset_msg += messagemedia_offset(unenc_response + offset_msg);
				if (pa_flags & (1 << 1)) offset_msg += 16;
			}
		}
		if (flags_poll & (1 << 4)) offset_msg += 4;
		if (flags_poll & (1 << 5)) offset_msg += 4;
		if (poll_cons == TL_POLL) {
			if (flags_poll & (1 << 12)) {
				int ccount = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8;
				for (int c = 0; c < ccount; c++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			}
			offset_msg += 8;
		}
		int pollres_cons = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		int flags_pollres = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags_pollres & (1 << 1)) {
			count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) {
				int pav_cons = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				int pav_flags = read_le(unenc_response + offset_msg, 4);
				offset_msg += 4;
				offset_msg += tlstr_len(unenc_response + offset_msg, true);
				if (pav_cons == TL_POLL_ANSWER_VOTERS) {
					if (pav_flags & (1 << 2)) {
						offset_msg += 4;
						int rv_count = read_le(unenc_response + offset_msg + 4, 4);
						offset_msg += 8;
						offset_msg += rv_count * 12;
					}
				} else {
					offset_msg += 4;
				}
			}
		}
		if (flags_pollres & (1 << 2)) offset_msg += 4;
		if (flags_pollres & (1 << 3)) {
			count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) offset_msg += 12;
		}
		if (flags_pollres & (1 << 4)) {
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) offset_msg += msgent_offset(unenc_response + offset_msg, NULL);
		}
		if (pollres_cons == TL_POLL_RESULTS && (flags_pollres & (1 << 5))) {
			offset_msg += messagemedia_offset(unenc_response + offset_msg);
		}
		if (flags_medpoll & (1 << 0)) {
			offset_msg += messagemedia_offset(unenc_response + offset_msg);
		}
		break;
	}
	case TL_MEDIA_DICE: {
		int flags_dice = read_le(unenc_response + offset_msg, 4);
		offset_msg += 8;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		if (flags_dice & (1 << 0)) {
			offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 16;
		}
		break;
	}
	case TL_MEDIA_STORY: {
		int flags_story = read_le(unenc_response + offset_msg, 4);
		offset_msg += 20;
		if (flags_story & (1 << 0)) offset_msg += story_offset(unenc_response + offset_msg);
		break;
	}
	case TL_MEDIA_GIVEAWAY: {
		int flags_give = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 8;
		if (flags_give & (1 << 1)) {
			count = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		}
		if (flags_give & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
		if (flags_give & (1 << 4)) offset_msg += 4;
		if (flags_give & (1 << 5)) offset_msg += 8;
		offset_msg += 4;
		break;
	}
	case TL_MEDIA_GIVEAWAY_RESULTS: {
		int flags_give = read_le(unenc_response + offset_msg, 4);
		offset_msg += 12;
		if (flags_give & (1 << 3)) offset_msg += 4;
		offset_msg += 12;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 8;
		if (flags_give & (1 << 4)) offset_msg += 4;
		if (flags_give & (1 << 5)) offset_msg += 8;
		if (flags_give & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += 4;
		break;
	}
	case TL_MEDIA_PAID_MEDIA: {
		offset_msg += 8;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += msgextmed_offset(unenc_response + offset_msg);
		break;
	}
	}
	return offset_msg;
}

int requestpeertype_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int rpt_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	int flags_rpt = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (rpt_cons) {
	case TL_REQUEST_PEER_TYPE_USER:
		if (flags_rpt & (1 << 0)) offset_msg += 4;
		if (flags_rpt & (1 << 1)) offset_msg += 4;
		break;
	case TL_REQUEST_PEER_TYPE_CHAT:
		if (flags_rpt & (1 << 3)) offset_msg += 4;
		if (flags_rpt & (1 << 4)) offset_msg += 4;
		if (flags_rpt & (1 << 1)) offset_msg += 8;
		if (flags_rpt & (1 << 2)) offset_msg += 8;
		break;
	case TL_REQUEST_PEER_TYPE_BROADCAST:
		if (flags_rpt & (1 << 3)) offset_msg += 4;
		if (flags_rpt & (1 << 1)) offset_msg += 8;
		if (flags_rpt & (1 << 2)) offset_msg += 8;
		break;
	}
	return offset_msg;
}

int keyboardbuttonstyle_offset(BYTE* unenc_response) {
	int s_cons = read_le(unenc_response, 4);
	if (s_cons == TL_KB_BUTTON_STYLE) {
		int s_flags = read_le(unenc_response + 4, 4);
		int off = 8;
		if (s_flags & (1 << 3)) off += 8; // icon:long
		return off;
	}
	return 4;
}

int keybutrow_offset(BYTE* unenc_response) {
	int offset_msg = 4;
	int count = read_le(unenc_response + offset_msg + 4, 4);
	offset_msg += 8;
	if (count <= 0 || count > 100) return offset_msg;
	for (int i = 0; i < count; i++) {
		int keybut_cons = read_le(unenc_response + offset_msg, 4);
		int flags_keybut = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		if (flags_keybut & (1 << 10)) offset_msg += keyboardbuttonstyle_offset(unenc_response + offset_msg);
		switch (keybut_cons) {
		case TL_KB_BUTTON:
		case TL_KB_BUTTON_PHONE:
		case TL_KB_BUTTON_GEO:
		case TL_KB_BUTTON_GAME:
		case TL_KB_BUTTON_BUY:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			break;
		case TL_KB_BUTTON_URL:
		case TL_KB_BUTTON_CALLBACK:
		case TL_KB_BUTTON_WEBVIEW:
		case TL_KB_BUTTON_SIMPLE_WEBVIEW:
		case TL_KB_BUTTON_COPY:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			break;
		case TL_KB_BUTTON_SWITCH_INLINE:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_keybut & (1 << 1)) {
				int count2 = read_le(unenc_response + offset_msg + 4, 4);
				offset_msg += 8 + count2 * 4;
			}
			break;
		case TL_KB_BUTTON_URL_AUTH:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_keybut & (1 << 0)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 4;
			break;
		case TL_INPUT_KB_BUTTON_URL_AUTH:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			if (flags_keybut & (1 << 1)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += inputuser_offset(unenc_response + offset_msg);
			break;
		case TL_KB_BUTTON_POLL:
			if (flags_keybut & (1 << 0)) offset_msg += 4;
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			break;
		case TL_INPUT_KB_BUTTON_USER:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += inputuser_offset(unenc_response + offset_msg);
			break;
		case TL_KB_BUTTON_USER:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 8;
			break;
		case TL_KB_BUTTON_REQUEST_PEER:
		case TL_INPUT_KB_BUTTON_REQUEST_PEER:
			offset_msg += tlstr_len(unenc_response + offset_msg, true);
			offset_msg += 4;
			offset_msg += requestpeertype_offset(unenc_response + offset_msg);
			offset_msg += 4;
			break;
		}
	}
	return offset_msg;
}

int replymarkup_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int reply_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	switch (reply_cons) {
	case TL_REPLY_KEYBOARD_HIDE:
		offset_msg += 4;
		break;
	case TL_REPLY_KEYBOARD_FORCE_REPLY: {
		int flags_reply = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags_reply & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	case TL_REPLY_KEYBOARD_MARKUP: {
		int flags_reply = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		if (count > 0 && count < 100) {
			for (int i = 0; i < count; i++) offset_msg += keybutrow_offset(unenc_response + offset_msg);
		}
		if (flags_reply & (1 << 3)) offset_msg += tlstr_len(unenc_response + offset_msg, true);
		break;
	}
	case TL_REPLY_INLINE_MARKUP: {
		int count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		if (count > 0 && count < 100) {
			for (int i = 0; i < count; i++) offset_msg += keybutrow_offset(unenc_response + offset_msg);
		}
		break;
	}
	}
	return offset_msg;
}

int msgreact_offset(BYTE* unenc_response) {
	int offset_msg = 4;
	int flags_msgreact = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	int count = read_le(unenc_response + offset_msg + 4, 4);
	offset_msg += 8;
	int i;
	for (i = 0; i < count; i++) {
		int flags_reactc = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		if (flags_reactc & (1 << 0)) offset_msg += 4;
		offset_msg += reaction_offset(unenc_response + offset_msg);
		offset_msg += 4;
	}
	if (flags_msgreact & (1 << 1)) {
		count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (i = 0; i < count; i++) {
			offset_msg += 24;
			offset_msg += reaction_offset(unenc_response + offset_msg);
		}
	}
	if (flags_msgreact & (1 << 4)) {
		count = read_le(unenc_response + offset_msg + 4, 4);
		offset_msg += 8;
		for (i = 0; i < count; i++) {
			int flags_reactor = read_le(unenc_response + offset_msg + 4, 4);
			offset_msg += 8;
			if (flags_reactor & (1 << 3)) offset_msg += 12;
			offset_msg += 4;
		}
	}
	return offset_msg;
}

int securefile_offset(BYTE* message) {
	int offset_msg = 4;
	if (read_le(message + offset_msg - 4, 4) == TL_SECURE_FILE_EMPTY) return offset_msg;
	offset_msg += 32;
	for (int j = 0; j < 2; j++) offset_msg += tlstr_len(message + offset_msg, true);
	return offset_msg;
}

int wallpaper_offset(BYTE* unenc_response) {
	int offset_msg = 0;
	int wallpaper_cons = read_le(unenc_response + offset_msg, 4);
	offset_msg += 4;
	if (wallpaper_cons == TL_WALLPAPER) {
		offset_msg += 8;
		int flags_wallpaper = read_le(unenc_response + offset_msg, 4);
		offset_msg += 12;
		offset_msg += tlstr_len(unenc_response + offset_msg, true);
		offset_msg += doc_offset(unenc_response + offset_msg);
		if (flags_wallpaper & (1 << 2)) offset_msg += wallset_offset(unenc_response + offset_msg);
	} else {
		offset_msg += 8;
		int flags_wallpaper = read_le(unenc_response + offset_msg, 4);
		offset_msg += 4;
		if (flags_wallpaper & (1 << 2)) offset_msg += wallset_offset(unenc_response + offset_msg);
	}
	return offset_msg;
}

int stargift_offset(BYTE* message) {
	int offset_msg = 0;
	int stargift_cons = read_le(message + offset_msg, 4);
	if (stargift_cons == TL_STAR_GIFT) {
		int stargift_flags = read_le(message + offset_msg + 4, 4);
		offset_msg += 16;
		offset_msg += doc_offset(message + offset_msg);
		offset_msg += 16;
		if (stargift_flags & (1 << 0)) offset_msg += 8;
		if (stargift_flags & (1 << 4)) offset_msg += 16;
		if (stargift_flags & (1 << 1)) offset_msg += 8;
		if (stargift_flags & (1 << 3)) offset_msg += 8;
		if (stargift_flags & (1 << 5)) offset_msg += tlstr_len(message + offset_msg, true);
		if (stargift_flags & (1 << 6)) offset_msg += 12;
		if (stargift_flags & (1 << 8)) offset_msg += 8;
		if (stargift_flags & (1 << 9)) offset_msg += 4;
	} else {
		offset_msg += 12;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 12;
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int stargiftatt_cons = read_le(message + offset_msg, 4);
			offset_msg += 4;
			if (stargiftatt_cons == TL_STAR_GIFT_ATT_MODEL || stargiftatt_cons == TL_STAR_GIFT_ATT_PATTERN) {
				offset_msg += tlstr_len(message + offset_msg, true);
				offset_msg += doc_offset(message + offset_msg);
				offset_msg += 4;
			} else if (stargiftatt_cons == TL_STAR_GIFT_ATT_BACKDROP) {
				offset_msg += tlstr_len(message + offset_msg, true);
				offset_msg += 20;
			} else if (stargiftatt_cons == TL_STAR_GIFT_ATT_ORIGINAL) {
				int startgiftatt_flags = read_le(message + offset_msg, 4);
				offset_msg += 4;
				if (startgiftatt_flags & (1 << 0)) offset_msg += 8;
				offset_msg += 12;
				if (startgiftatt_flags & (1 << 1)) offset_msg += textwithent_offset(message + offset_msg);
			}
		}
		offset_msg += 8;
	}
	return offset_msg;
}

int chattheme_offset(BYTE* buf) {
	int cons = read_le(buf, 4);
	int offset = 4;
	if (cons == TL_CHAT_THEME) {
		offset += tlstr_len(buf + offset, true);
	} else if (cons == TL_CHAT_THEME_UNIQUE_GIFT) {
		offset += stargift_offset(buf + offset);
		int count = read_le(buf + offset + 4, 4);
		offset += 8;
		for (int i = 0; i < count; i++) {
			int flags = read_le(buf + offset + 4, 4);
			offset += 16;
			if (flags & (1 << 3)) offset += 4;
			if (flags & (1 << 0)) offset += 8 + read_le(buf + offset + 4, 4) * 4;
			if (flags & (1 << 1)) offset += wallpaper_offset(buf + offset);
		}
	}
	return offset;
}

int msgact_offset(BYTE* message) {
	int msgact_cons = read_le(message, 4);
	int offset_msg = 4;
	switch (msgact_cons) {
	case TL_ACTION_CHAT_CREATE:
	case TL_ACTION_CHAT_EDIT_TITLE: {
		offset_msg += tlstr_len(message + offset_msg, true);
		if (msgact_cons == TL_ACTION_CHAT_CREATE) {
			int count = read_le(message + offset_msg + 4, 4);
			offset_msg += 8;
			for (int i = 0; i < count; i++) offset_msg += 8;
		}
		break;
	}
	case TL_ACTION_CHANNEL_CREATE: {
		offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	case TL_ACTION_CHAT_EDIT_PHOTO:
		offset_msg += photo_offset(message + offset_msg);
		break;
	case TL_ACTION_CHAT_DELETE_PHOTO:
		break;
	case TL_ACTION_CHAT_ADD_USER: {
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 8;
		break;
	}
	case TL_ACTION_CHAT_DELETE_USER:
		offset_msg += 8;
		break;
	case TL_ACTION_CHAT_JOINED_BY_LINK:
		offset_msg += 8;
		break;
	case TL_ACTION_CUSTOM_ACTION:
		offset_msg += tlstr_len(message + offset_msg, true);
		break;
	case TL_ACTION_WEBVIEW_DATA_SENT:
		offset_msg += tlstr_len(message + offset_msg, true);
		break;
	case TL_ACTION_CHAT_MIGRATE_TO:
		offset_msg += 8;
		break;
	case TL_ACTION_CHANNEL_MIGRATE_FROM:
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 8;
		break;
	case TL_ACTION_GAME_SCORE:
	case TL_ACTION_GIVEAWAY_RESULTS:
		offset_msg += 12;
		break;
	case TL_ACTION_PAYMENT_SENT_ME: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 8;
		offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 0)) {
			int flags_pri = read_le(message + offset_msg + 4, 4);
			offset_msg += 8;
			if (flags_pri & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
			if (flags_pri & (1 << 1)) offset_msg += tlstr_len(message + offset_msg, true);
			if (flags_pri & (1 << 2)) offset_msg += tlstr_len(message + offset_msg, true);
			if (flags_pri & (1 << 3)) {
				offset_msg += 4;
				for (int i = 0; i < 6; i++) offset_msg += tlstr_len(message + offset_msg, true);
			}
		}
		if (flags & (1 << 1)) offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 4)) offset_msg += 4;
		break;
	}
	case TL_ACTION_PAYMENT_SENT: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 8;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 4)) offset_msg += 4;
		break;
	}
	case TL_ACTION_PHONE_CALL: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 12;
		if (flags & (1 << 0)) offset_msg += 4;
		if (flags & (1 << 1)) offset_msg += 4;
		break;
	}
	case TL_ACTION_BOT_ALLOWED: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 2)) {
			int bot_cons = read_le(message + offset_msg, 4);
			offset_msg += 4;
			if (bot_cons == TL_BOT_APP_NOT_MODIFIED) break;
			int flags_bot = read_le(message + offset_msg, 4);
			offset_msg += 20;
			for (int i = 0; i < 3; i++) offset_msg += tlstr_len(message + offset_msg, true);
			offset_msg += photo_offset(message + offset_msg);
			if (flags_bot & (1 << 0)) offset_msg += doc_offset(message + offset_msg);
			offset_msg += 8;
		}
		break;
	}
	case TL_ACTION_SECURE_VALUES_SENT_ME: {
		int i;
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (i = 0; i < count; i++) {
			offset_msg += 4;
			int flags = read_le(message + offset_msg, 4);
			offset_msg += 8;
			if (flags & (1 << 0)) {
				offset_msg += 4;
				for (int j = 0; j < 3; j++) offset_msg += tlstr_len(message + offset_msg, true);
			}
			for (int k = 1; k < 4; k++) if (flags & (1 << k)) offset_msg += securefile_offset(message + offset_msg);
			for (int l = 0; l < 2; l++) {
				if ((l == 0 && (flags & (1 << 6))) || (l == 1 && (flags & (1 << 4)))) {
					int count2 = read_le(message + offset_msg + 4, 4);
					offset_msg += 8;
					for (int j = 0; j < count2; j++) offset_msg += securefile_offset(message + offset_msg);
				}
			}
			if (flags & (1 << 5)) {
				offset_msg += 4;
				offset_msg += tlstr_len(message + offset_msg, true);
			}
			offset_msg += tlstr_len(message + offset_msg, true);
		}
		offset_msg += 4;
		for (i = 0; i < 3; i++) offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	case TL_ACTION_SECURE_VALUES_SENT: {
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 4;
		break;			 
	}
	case TL_ACTION_GEO_PROXIMITY_REACHED:
		offset_msg += 28;
		break;
	case TL_ACTION_GROUP_CALL: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 24;
		if (flags & (1 << 0)) offset_msg += 4;
		break;
	}
	case TL_ACTION_INVITE_TO_GROUP_CALL: {
		offset_msg += 20;
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 8;
		break;
	}
	case TL_ACTION_SET_MESSAGES_TTL: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 8;
		if (flags & (1 << 0)) offset_msg += 8;
		break;
	}
	case TL_ACTION_GROUP_CALL_SCHEDULED:
		offset_msg += 24;
		break;
	case TL_ACTION_SET_CHAT_THEME:
		offset_msg += chattheme_offset(message + offset_msg);
		break;
	case TL_ACTION_WEBVIEW_DATA_SENT_ME: {
		for (int i = 0; i < 2; i++) offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	case TL_ACTION_GIFT_PREMIUM: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 12;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 0)) offset_msg += 8;
		if (flags & (1 << 1)) offset_msg += textwithent_offset(message + offset_msg);
		break;
	}
	case TL_ACTION_TOPIC_CREATE: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 4;
		if (flags & (1 << 0)) offset_msg += 8;
		break;
	}
	case TL_ACTION_TOPIC_EDIT: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 1)) offset_msg += 8;
		if (flags & (1 << 2)) offset_msg += 4;
		if (flags & (1 << 3)) offset_msg += 4;
		break;
	}
	case TL_ACTION_SUGGEST_PROFILE_PHOTO:
		offset_msg += photo_offset(message + offset_msg);
		break;
	case TL_ACTION_REQUESTED_PEER: {
		offset_msg += 4;
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) offset_msg += 12;
		break;
	}
	case TL_ACTION_SET_CHAT_WALLPAPER: {
		offset_msg += 4;
		offset_msg += wallpaper_offset(message + offset_msg);
		break;
	}
	case TL_ACTION_GIFT_CODE: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 1)) offset_msg += 12;
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 2)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 2)) offset_msg += 8;
		if (flags & (1 << 3)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 3)) offset_msg += 8;
		if (flags & (1 << 4)) offset_msg += textwithent_offset(message + offset_msg);
		break;
	}
	case TL_ACTION_GIVEAWAY_LAUNCH: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		if (flags & (1 << 0)) offset_msg += 8;
		break;
	}
	case TL_ACTION_BOOST_APPLY:
		offset_msg += 4;
		break;
	case TL_ACTION_REQUESTED_PEER_SENT_ME: {
		offset_msg += 4;
		int count = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		for (int i = 0; i < count; i++) {
			int rpeer_cons = read_le(message + offset_msg, 4);
			offset_msg += 4;
			int flags = read_le(message + offset_msg, 4);
			offset_msg += 12;
			if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
			if (rpeer_cons == TL_REQUESTED_PEER_USER) {
				if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
				if (flags & (1 << 1)) offset_msg += tlstr_len(message + offset_msg, true);
			} else if (rpeer_cons == TL_REQUESTED_PEER_CHANNEL) {
				if (flags & (1 << 1)) offset_msg += tlstr_len(message + offset_msg, true);
			}
			if (flags & (1 << 2)) offset_msg += photo_offset(message + offset_msg);
		}
		break;
	}
	case TL_ACTION_PAYMENT_REFUNDED: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 16;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 8;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 4;
		for (int i = 0; i < 2; i++) offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	case TL_ACTION_GIFT_STARS: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 16;
		if (flags & (1 << 0)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags & (1 << 0)) offset_msg += 8;
		if (flags & (1 << 1)) offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	case TL_ACTION_PRIZE_STARS:
		offset_msg += 12;
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 16;
		break;
	case TL_ACTION_STAR_GIFT: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += stargift_offset(message + offset_msg);
		if (flags & (1 << 1)) offset_msg += textwithent_offset(message + offset_msg);
		if (flags & (1 << 4)) offset_msg += 8;
		if (flags & (1 << 5)) offset_msg += 4;
		if (flags & (1 << 8)) offset_msg += 8;
		break;
	}
	case TL_ACTION_STAR_GIFT_UNIQUE: {
		int flags = read_le(message + offset_msg, 4);
		offset_msg += 4;
		offset_msg += stargift_offset(message + offset_msg);
		if (flags & (1 << 3)) offset_msg += 4;
		if (flags & (1 << 4)) offset_msg += 8;
		break;
	}
	} 
	return offset_msg;
}

int msgrpl_offset(BYTE* message) {
	int offset_msg = 0;
	if (read_le(message + offset_msg, 4) == TL_REPLY_STORY_HEADER) offset_msg += 20;
	else {
		int flags_msgrpl = read_le(message + offset_msg + 4, 4);
		offset_msg += 8;
		if (flags_msgrpl & (1 << 4)) offset_msg += 4;
		if (flags_msgrpl & (1 << 0)) offset_msg += 12;
		if (flags_msgrpl & (1 << 5)) offset_msg += msgfwd_offset(message + offset_msg);
		if (flags_msgrpl & (1 << 8)) offset_msg += messagemedia_offset(message + offset_msg);
		if (flags_msgrpl & (1 << 1)) offset_msg += 4;
		if (flags_msgrpl & (1 << 6)) offset_msg += tlstr_len(message + offset_msg, true);
		if (flags_msgrpl & (1 << 7)) {
			int count = read_le(message + offset_msg + 4, 4);
			offset_msg += 8;
			for (int j = 0; j < count; j++) offset_msg += msgent_offset(message + offset_msg, NULL);
		}
		if (flags_msgrpl & (1 << 10)) offset_msg += 4;
		if (flags_msgrpl & (1 << 11)) offset_msg += 4;
		if (flags_msgrpl & (1 << 12)) offset_msg += tlstr_len(message + offset_msg, true);
	}
	return offset_msg;
}

int sendmsgaction_offset(BYTE* message) {
	int offset_msg = 4;
	int cons = read_le(message, 4);
	switch (cons) {
	case TL_SEND_MSG_UPLOAD_VIDEO_ACTION:
	case TL_SEND_MSG_UPLOAD_AUDIO_ACTION:
	case TL_SEND_MSG_UPLOAD_PHOTO_ACTION:
	case TL_SEND_MSG_UPLOAD_ROUND_ACTION:
	case TL_SEND_MSG_HISTORY_IMPORT:
		offset_msg += 4;
		break;
	case TL_SEND_MSG_EMOJI_INTERACTION_SEEN:
		offset_msg += tlstr_len(message + offset_msg, true);
		break;
	case TL_SEND_MSG_EMOJI_INTERACTION:
		offset_msg += tlstr_len(message + offset_msg, true);
		offset_msg += 8;
		offset_msg += tlstr_len(message + offset_msg, true);
		break;
	}
	return offset_msg;
}

int peernotifyset_offset(BYTE* unenc_response) {
	int offset = 0;
	int flags_pns = read_le(unenc_response + offset + 4, 4);
	offset += 8;
	for (int j = 0; j < 11; j++) {
		if (flags_pns & (1 << j)) {
			if (j < 3 || j == 6 || j== 7) offset += 4;
			else {
				int notsound_cons = read_le(unenc_response + offset, 4);
				offset += 4;
				if (notsound_cons == TL_NOTIFICATION_SOUND_LOCAL) {
					offset += tlstr_len(unenc_response + offset, true);
					offset += tlstr_len(unenc_response + offset, true);
				} else if (notsound_cons == TL_NOTIFICATION_SOUND_RINGTONE) offset += 8;
			}
		}
	}
	return offset;
}

int botinfo_offset(BYTE* unenc_response) {
	int offset = 0;
	int flags_bots = read_le(unenc_response + offset + 4, 4);
	offset += 8;
	if (flags_bots & (1 << 0)) offset += 8;
	if (flags_bots & (1 << 1)) offset += tlstr_len(unenc_response + offset, true);
	if (flags_bots & (1 << 4)) offset += photo_offset(unenc_response + offset);
	if (flags_bots & (1 << 4)) offset += doc_offset(unenc_response + offset);
	if (flags_bots & (1 << 2)) {
		int count = read_le(unenc_response + offset + 4, 4);
		offset += 8;
		for (int k = 0; k < count; k++) {
			offset += 4;
			offset += tlstr_len(unenc_response + offset, true);
			offset += tlstr_len(unenc_response + offset, true);
		}
	}
	if (flags_bots & (1 << 3)) {
		int botmenu_cons = read_le(unenc_response + offset, 4);
		offset += 4;
		if (botmenu_cons == TL_BOT_MENU_BUTTON) {
			offset += tlstr_len(unenc_response + offset, true);
			offset += tlstr_len(unenc_response + offset, true);
		}
	}
	if (flags_bots & (1 << 7)) offset += tlstr_len(unenc_response + offset, true);
	if (flags_bots & (1 << 8)) {
		int flags_botapp = read_le(unenc_response + offset + 4, 4);
		offset += 8;
		if (flags_botapp & (1 << 0)) offset += tlstr_len(unenc_response + offset, true);
		for (int k = 1; k < 5; k++) if (flags_botapp & (1 << k)) offset += 4;
	}
	if (flags_bots & (1 << 9)) {
		int flags_botver = read_le(unenc_response + offset + 4, 4);
		offset += 16;
		offset += tlstr_len(unenc_response + offset, true);
		if (flags_botver & (1 << 0)) offset += tlstr_len(unenc_response + offset, true);
	}
	return offset;
}

int exchatinv_offset(BYTE* unenc_response) {
	int offset = 0;
	int exchatinv_cons = read_le(unenc_response + offset, 4);
	offset += 4;
	if (exchatinv_cons == TL_CHAT_INVITE_EXPORTED) {
		int flags_exchatinv = read_le(unenc_response + offset, 4);
		offset += 4;
		offset += tlstr_len(unenc_response + offset, true);
		offset += 12;
		for (int j = 1; j < 11; j++) {
			if (j == 5 || j == 6 || j == 8 || j == 9) continue;
			if (flags_exchatinv & (1 << j)) offset += 4;
		}
		if (flags_exchatinv & (1 << 8)) offset += tlstr_len(unenc_response + offset, true);
		if (flags_exchatinv & (1 << 9)) offset += 16;
	}
	return offset;
}

int chatreactions_offset(BYTE* unenc_response, Peer* peer) {
	int reaction_cons = read_le(unenc_response, 4);
	int offset = 4;
	if (reaction_cons == TL_CHAT_REACTIONS_SOME) {
		int count = read_le(unenc_response + offset + 4, 4);
		offset += 8;
		if (peer) peer->reaction_list = new std::vector<wchar_t*>();
		for (int k = 0; k < count; k++) {
			int reactiontype_cons = read_le(unenc_response + offset, 4);
			offset += 4;
			if (reactiontype_cons == TL_REACTION_EMOJI) {
				if (peer) {
					wchar_t emoji_str[10] = {0};
					read_string(unenc_response + offset, emoji_str);
					wchar_t file_name[50];
					file_name[0] = 0;
					wemoji_to_path(emoji_str, file_name, false);
					wchar_t* emoji = _wcsdup(file_name);
					peer->reaction_list->push_back(emoji);
				}
				offset += tlstr_len(unenc_response + offset, true);
			} else if (reactiontype_cons == TL_REACTION_CUSTOM_EMOJI) {
				if (peer) {
					__int64 document_id = read_le(unenc_response + offset, 8);
					wchar_t path[36];
					swprintf(path, L"/%016I64X", document_id);
					path[0] = 1;
					wchar_t* emoji = _wcsdup(path);
					peer->reaction_list->push_back(emoji);
				}
				offset += 8;
			}
		}
	} else if (reaction_cons == TL_CHAT_REACTIONS_NONE && peer) peer->reaction_list = NULL;
	else offset += 4;
	return offset;
}