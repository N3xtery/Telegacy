/*
Copyright © 2026 N3xtery

This file is part of Telegacy.

Telegacy is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

Telegacy is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with Telegacy. If not, see <https://www.gnu.org/licenses/>. 
*/

// Telegram TL constructor / method IDs (layer 225), shared by offsets.cpp and helpers.cpp.
// Values come from the official schema.json (signed ids converted to unsigned 32-bit).

// Drafts & Topics
#define TL_DRAFT_MESSAGE_EMPTY              0x1b0c841a // draftMessageEmpty
#define TL_DRAFT_MESSAGE                    0x96eaa5eb // draftMessage
#define TL_INPUT_REPLY_TO_MSG               0x3bd4b7c2 // inputReplyToMessage
#define TL_INPUT_REPLY_TO_STORY             0x5881323a // inputReplyToStory
#define TL_FORUM_TOPIC                      0xfcdad815 // forumTopic
#define TL_FORUM_TOPIC_DELETED              0x023f109b // forumTopicDeleted

// Channel Emoji Status
#define TL_EMOJI_STATUS                     0xe7ff068a // emojiStatus
#define TL_EMOJI_STATUS_EMPTY               0x2de11aae // emojiStatusEmpty

// Media (Dice)
#define TL_MEDIA_DICE                       0x08cbec07 // messageMediaDice

// Keyboard Buttons
#define TL_KB_BUTTON                        0x7d170cff // keyboardButton
#define TL_KB_BUTTON_PHONE                  0x417efd8f // keyboardButtonRequestPhone
#define TL_KB_BUTTON_GEO                    0xaa40f94d // keyboardButtonRequestGeoLocation
#define TL_KB_BUTTON_GAME                   0x89c590f9 // keyboardButtonGame
#define TL_KB_BUTTON_BUY                    0x3fa53905 // keyboardButtonBuy
#define TL_KB_BUTTON_URL                    0xd80c25ec // keyboardButtonUrl
#define TL_KB_BUTTON_CALLBACK               0xe62bc960 // keyboardButtonCallback
#define TL_KB_BUTTON_WEBVIEW                0xe846b1a0 // keyboardButtonWebView
#define TL_KB_BUTTON_SIMPLE_WEBVIEW         0xe15c4370 // keyboardButtonSimpleWebView
#define TL_KB_BUTTON_COPY                   0xbcc4af10 // keyboardButtonCopy
#define TL_KB_BUTTON_SWITCH_INLINE          0x991399fc // keyboardButtonSwitchInline
#define TL_KB_BUTTON_URL_AUTH               0xf51006f9 // keyboardButtonUrlAuth
#define TL_INPUT_KB_BUTTON_URL_AUTH         0x68013e72 // inputKeyboardButtonUrlAuth
#define TL_KB_BUTTON_POLL                   0x7a11d782 // keyboardButtonRequestPoll
#define TL_INPUT_KB_BUTTON_USER             0x7d5e07c7 // inputKeyboardButtonUserProfile
#define TL_KB_BUTTON_USER                   0xc0fd5d09 // keyboardButtonUserProfile
#define TL_KB_BUTTON_REQUEST_PEER           0x5b0f15f5 // keyboardButtonRequestPeer
#define TL_INPUT_KB_BUTTON_REQUEST_PEER     0x02b78156 // inputKeyboardButtonRequestPeer

// Star Gifts & Attributes
#define TL_STAR_GIFT                        0x313a9547 // starGift
#define TL_STAR_GIFT_ATT_MODEL              0x565251e2 // starGiftAttributeModel
#define TL_STAR_GIFT_ATT_PATTERN            0x4e7085ea // starGiftAttributePattern
#define TL_STAR_GIFT_ATT_BACKDROP           0x9f2504e4 // starGiftAttributeBackdrop
#define TL_STAR_GIFT_ATT_ORIGINAL           0xe0bff26c // starGiftAttributeOriginalDetails

// Service Message Actions & Requests
#define TL_ACTION_WEBVIEW_DATA_SENT         0xb4c38cb5 // messageActionWebViewDataSent
#define TL_ACTION_GAME_SCORE                0x92a72876 // messageActionGameScore
#define TL_ACTION_GIVEAWAY_RESULTS          0x87e2f155 // messageActionGiveawayResults
#define TL_ACTION_PAYMENT_SENT_ME           0xffa00ccc // messageActionPaymentSentMe
#define TL_ACTION_PAYMENT_SENT              0xc624b16e // messageActionPaymentSent
#define TL_ACTION_BOT_ALLOWED               0xc516d679 // messageActionBotAllowed
#define TL_BOT_APP_NOT_MODIFIED             0x5da674b7 // botAppNotModified
#define TL_ACTION_SECURE_VALUES_SENT_ME     0x1b287353 // messageActionSecureValuesSentMe
#define TL_ACTION_SECURE_VALUES_SENT        0xd95c6154 // messageActionSecureValuesSent
#define TL_ACTION_GEO_PROXIMITY_REACHED     0x98e0d697 // messageActionGeoProximityReached
#define TL_ACTION_GROUP_CALL                0x7a0d7f42 // messageActionGroupCall
#define TL_ACTION_INVITE_TO_GROUP_CALL      0x502f92f7 // messageActionInviteToGroupCall
#define TL_ACTION_SET_MESSAGES_TTL          0x3c134d7b // messageActionSetMessagesTTL
#define TL_ACTION_GROUP_CALL_SCHEDULED      0xb3a07661 // messageActionGroupCallScheduled
#define TL_ACTION_WEBVIEW_DATA_SENT_ME      0x47dd8079 // messageActionWebViewDataSentMe
#define TL_ACTION_GIFT_PREMIUM              0x48e91302 // messageActionGiftPremium
#define TL_ACTION_SUGGEST_PROFILE_PHOTO     0x57de635e // messageActionSuggestProfilePhoto
#define TL_ACTION_REQUESTED_PEER            0x31518e9b // messageActionRequestedPeer
#define TL_ACTION_GIFT_CODE                 0x31c48347 // messageActionGiftCode
#define TL_ACTION_GIVEAWAY_LAUNCH           0xa80f51e4 // messageActionGiveawayLaunch
#define TL_ACTION_BOOST_APPLY               0xcc02aa6d // messageActionBoostApply
#define TL_ACTION_REQUESTED_PEER_SENT_ME    0x93b31848 // messageActionRequestedPeerSentMe
#define TL_REQUESTED_PEER_USER              0xd62ff46a // requestedPeerUser
#define TL_REQUESTED_PEER_CHANNEL           0x8ba403e4 // requestedPeerChannel
#define TL_ACTION_PAYMENT_REFUNDED          0x41b3e202 // messageActionPaymentRefunded
#define TL_ACTION_GIFT_STARS                0x45d5b021 // messageActionGiftStars
#define TL_ACTION_PRIZE_STARS               0xb00c47a2 // messageActionPrizeStars
#define TL_ACTION_STAR_GIFT                 0xea2c31d3 // messageActionStarGift
#define TL_ACTION_STAR_GIFT_UNIQUE          0xe6c31522 // messageActionStarGiftUnique

// Reply Headers
#define TL_REPLY_STORY_HEADER               0x0e5af939 // messageReplyStoryHeader

// Send Message Actions
#define TL_SEND_MSG_UPLOAD_VIDEO            0xe9763aec // sendMessageUploadVideoAction
#define TL_SEND_MSG_UPLOAD_AUDIO            0xf351d7ab // sendMessageUploadAudioAction
#define TL_SEND_MSG_UPLOAD_PHOTO            0xd1d34a26 // sendMessageUploadPhotoAction
#define TL_SEND_MSG_UPLOAD_ROUND            0x243e1c66 // sendMessageUploadRoundAction
#define TL_SEND_MSG_HISTORY_IMPORT          0xdbda9246 // sendMessageHistoryImportAction
#define TL_SEND_MSG_EMOJI_INTERACTION_SEEN  0xb665902e // sendMessageEmojiInteractionSeen
#define TL_SEND_MSG_EMOJI_INTERACTION       0x25972bcb // sendMessageEmojiInteraction

// Peer Notifications & Bot Menu & Invites & Reactions
#define TL_NOTIFICATION_SOUND_LOCAL         0x830b9ae4 // notificationSoundLocal
#define TL_NOTIFICATION_SOUND_RINGTONE      0xff6c8049 // notificationSoundRingtone
#define TL_BOT_MENU_BUTTON                  0xc7b57ce6 // botMenuButton
#define TL_CHAT_INVITE_EXPORTED             0xa22cbd96 // chatInviteExported
#define TL_CHAT_REACTIONS_SOME              0x661d4037 // chatReactionsSome
#define TL_REACTION_EMOJI                   0x1b2286b8 // reactionEmoji
#define TL_REACTION_CUSTOM_EMOJI            0x8935fc73 // reactionCustomEmoji
#define TL_CHAT_REACTIONS_NONE              0xeafc32bc // chatReactionsNone
#define TL_CHAT_REACTIONS_ALL              0x52928bca // chatReactionsAll

// Core Input Peers & Users & Channels
#define TL_INPUT_PEER_CHAT                  0x35a95cb9 // inputPeerChat
#define TL_INPUT_PEER_USER                  0xdde8a54c // inputPeerUser
#define TL_INPUT_PEER_CHANNEL               0x27bcbbfc // inputPeerChannel
#define TL_INPUT_PEER_USER_FROM_MESSAGE     0xa87b0a1c // inputPeerUserFromMessage
#define TL_INPUT_PEER_CHANNEL_FROM_MESSAGE  0xbd2a0840 // inputPeerChannelFromMessage
#define TL_INPUT_USER                       0xf21158c6 // inputUser
#define TL_INPUT_USER_FROM_MESSAGE          0x1da448e2 // inputUserFromMessage
#define TL_INPUT_CHANNEL                    0xf35aec28 // inputChannel
#define TL_INPUT_CHANNEL_FROM_MESSAGE       0x5b934f9d // inputChannelFromMessage

// Geo & Empty Objects
#define TL_GEO_POINT                        0xb2a2f663 // geoPoint
#define TL_PHOTO_EMPTY                      0x2331b22d // photoEmpty
#define TL_DOCUMENT_EMPTY                   0x36f8c871 // documentEmpty

// RichText
#define TL_TEXT_EMPTY                       0xdc3d824f // textEmpty
#define TL_TEXT_PLAIN                       0x744694e0 // textPlain
#define TL_TEXT_URL                         0x3c2884c1 // textUrl
#define TL_TEXT_EMAIL                       0xde5a0dd6 // textEmail
#define TL_TEXT_PHONE                       0x1ccb966a // textPhone
#define TL_TEXT_ANCHOR                      0x35553762 // textAnchor
#define TL_TEXT_CONCAT                      0x7e6260d7 // textConcat
#define TL_TEXT_IMAGE                       0x081ccf4f // textImage

// Message Entities
#define TL_ENTITY_MENTION_NAME              0xdc7b1140 // messageEntityMentionName
#define TL_ENTITY_INPUT_MENTION_NAME        0x208e68c9 // inputMessageEntityMentionName
#define TL_ENTITY_BOLD                      0xbd610bc9 // messageEntityBold
#define TL_ENTITY_ITALIC                    0x826f8b60 // messageEntityItalic
#define TL_ENTITY_UNDERLINE                 0x9c4e7e8b // messageEntityUnderline
#define TL_ENTITY_STRIKE                    0xbf0693d4 // messageEntityStrike
#define TL_ENTITY_BLOCKQUOTE                0xf1ccaaac // messageEntityBlockquote
#define TL_ENTITY_CODE                      0x28a20571 // messageEntityCode
#define TL_ENTITY_PRE                       0x73924be0 // messageEntityPre
#define TL_ENTITY_URL                       0x6ed02538 // messageEntityUrl
#define TL_ENTITY_TEXT_URL                  0x76a6d327 // messageEntityTextUrl
#define TL_ENTITY_SPOILER                   0x32ca960f // messageEntitySpoiler
#define TL_ENTITY_CUSTOM_EMOJI              0xc8cf05f8 // messageEntityCustomEmoji

// Extended Media, Secure File, Wallpaper
#define TL_MSG_EXTENDED_MEDIA_PREVIEW       0xad628cc8 // messageExtendedMediaPreview
#define TL_SECURE_FILE_EMPTY                0x64199744 // secureFileEmpty
#define TL_WALLPAPER                        0xa437c3ed // wallPaper

// Reply Markups & Request Peer Types & Keyboard Styles
#define TL_REPLY_KEYBOARD_HIDE              0xa03e5b85 // replyKeyboardHide
#define TL_REPLY_KEYBOARD_FORCE_REPLY       0x86b40b08 // replyKeyboardForceReply
#define TL_REPLY_KEYBOARD_MARKUP            0x85dd99d1 // replyKeyboardMarkup
#define TL_REPLY_INLINE_MARKUP              0x48a30254 // replyInlineMarkup
#define TL_REQUEST_PEER_TYPE_USER           0x5f3b8a00 // requestPeerTypeUser
#define TL_REQUEST_PEER_TYPE_CHAT           0xc9f06e1b // requestPeerTypeChat
#define TL_REQUEST_PEER_TYPE_BROADCAST      0x339bef6c // requestPeerTypeBroadcast
#define TL_KB_BUTTON_STYLE                  0x4fdd3430 // keyboardButtonStyle

// Input Sticker Sets
#define TL_INPUT_STICKER_SET_ID             0x9de7a269 // inputStickerSetID
#define TL_INPUT_STICKER_SET_SHORT_NAME     0x861cc8a0 // inputStickerSetShortName
#define TL_INPUT_STICKER_SET_DICE           0xe67f520e // inputStickerSetDice

// Photo & Video Sizes
#define TL_PHOTO_SIZE                       0x75c78e60 // photoSize
#define TL_PHOTO_CACHED_SIZE                0x021e1ad6 // photoCachedSize
#define TL_PHOTO_STRIPPED_SIZE              0xe0b0bc2e // photoStrippedSize
#define TL_PHOTO_PATH_SIZE                  0xd8214d41 // photoPathSize
#define TL_VIDEO_SIZE                       0xde33b094 // videoSize
#define TL_VIDEO_SIZE_EMOJI_MARKUP          0xf85c413c // videoSizeEmojiMarkup
#define TL_VIDEO_SIZE_STICKER_MARKUP        0x0da082fe // videoSizeStickerMarkup

// Story & Privacy & Media Areas
#define TL_STORY_ITEM_DELETED               	0x51e6ee4f // storyItemDeleted
#define TL_STORY_ITEM_SKIPPED               	0xffadc913 // storyItemSkipped
#define TL_PRIVACY_ALLOW_USERS              	0xb8905fb2 // privacyValueAllowUsers
#define TL_PRIVACY_DISALLOW_USERS           	0xe4621141 // privacyValueDisallowUsers
#define TL_PRIVACY_ALLOW_CHAT_PARTICIPANTS  	0x6b134e8e // privacyValueAllowChatParticipants
#define TL_PRIVACY_DISALLOW_CHAT_PARTICIPANTS 	0x41c87565 // privacyValueDisallowChatParticipants
#define TL_MEDIA_AREA_VENUE                 	0xbe82db9c // mediaAreaVenue
#define TL_MEDIA_AREA_GEO_POINT             	0xcad5452d // mediaAreaGeoPoint
#define TL_MEDIA_AREA_SUGGESTED_REACTION    	0x14455871 // mediaAreaSuggestedReaction
#define TL_MEDIA_AREA_CHANNEL_POST          	0x770416af // mediaAreaChannelPost
#define TL_INPUT_MEDIA_AREA_VENUE           	0xb282217f // inputMediaAreaVenue
#define TL_INPUT_MEDIA_AREA_CHANNEL_POST    	0x2271f2bf // inputMediaAreaChannelPost
#define TL_MEDIA_AREA_URL                   	0x37381085 // mediaAreaUrl
#define TL_MEDIA_AREA_WEATHER               	0x49a6549c // mediaAreaWeather

// Message Media
#define TL_MEDIA_VENUE                      0x2ec0533f // messageMediaVenue
#define TL_MEDIA_GEO_LIVE                   0xb940c666 // messageMediaGeoLive
#define TL_MEDIA_WEB_PAGE                   0xddf10c3b // messageMediaWebPage
#define TL_MEDIA_GAME                       0xfdb19008 // messageMediaGame
#define TL_MEDIA_INVOICE                    0xf6a548d3 // messageMediaInvoice
#define TL_MEDIA_STORY                      0x68cb6283 // messageMediaStory
#define TL_MEDIA_GIVEAWAY                   0xaa073beb // messageMediaGiveaway
#define TL_MEDIA_GIVEAWAY_RESULTS           0xceaa3ea1 // messageMediaGiveawayResults
#define TL_MEDIA_PAID_MEDIA                 0xa8852491 // messageMediaPaidMedia
#define TL_WEB_PAGE_EMPTY                   0x211a1788 // webPageEmpty
#define TL_WEB_PAGE_PENDING                 0xb0d13e47 // webPagePending
#define TL_WEB_PAGE                         0xe89c45b2 // webPage
#define TL_WEB_PAGE_NOT_MODIFIED            0x7311ca11 // webPageNotModified
#define TL_WEB_PAGE_ATT_THEME               0x54b56617 // webPageAttributeTheme
#define TL_WEB_PAGE_ATT_STORY               0x2e94c3e7 // webPageAttributeStory
#define TL_WEB_PAGE_ATT_STICKER_SET         0x50cc03d3 // webPageAttributeStickerSet
#define TL_WEB_DOCUMENT                     0x1c570ed1 // webDocument
#define TL_POLL                             0x966e2dbf // poll
#define TL_POLL_ANSWER                      0x4b7d786a // pollAnswer
#define TL_POLL_ANSWER_VOTERS               0x3645230a // pollAnswerVoters
#define TL_POLL_RESULTS                     0xba7bb15e // pollResults

// Page Blocks (Instant View)
#define TL_PAGE_BLOCK_UNSUPPORTED           0x13567e8a // pageBlockUnsupported
#define TL_PAGE_BLOCK_DIVIDER               0xdb20b188 // pageBlockDivider
#define TL_PAGE_BLOCK_AUTHOR_DATE           0xbaafe5e0 // pageBlockAuthorDate
#define TL_PAGE_BLOCK_PREFORMATTED          0xc070d93e // pageBlockPreformatted
#define TL_PAGE_BLOCK_ANCHOR                0xce0d37b0 // pageBlockAnchor
#define TL_PAGE_BLOCK_LIST                  0xe4e88011 // pageBlockList
#define TL_PAGE_LIST_ITEM_TEXT              0xb92fb6cd // pageListItemText
#define TL_PAGE_BLOCK_BLOCKQUOTE            0x263d7c26 // pageBlockBlockquote
#define TL_PAGE_BLOCK_PULLQUOTE             0x4f4456d3 // pageBlockPullquote
#define TL_PAGE_BLOCK_PHOTO                 0x1759c560 // pageBlockPhoto
#define TL_PAGE_BLOCK_VIDEO                 0x7c8fe7b6 // pageBlockVideo
#define TL_PAGE_BLOCK_COVER                 0x39f23300 // pageBlockCover
#define TL_PAGE_BLOCK_EMBED                 0xa8718dc5 // pageBlockEmbed
#define TL_PAGE_BLOCK_EMBED_POST            0xf259a80b // pageBlockEmbedPost
#define TL_PAGE_BLOCK_COLLAGE               0x65a0fa4d // pageBlockCollage
#define TL_PAGE_BLOCK_SLIDESHOW             0x031f9590 // pageBlockSlideshow
#define TL_PAGE_BLOCK_CHANNEL               0xef1751b5 // pageBlockChannel
#define TL_PAGE_BLOCK_AUDIO                 0x804361ea // pageBlockAudio
#define TL_PAGE_BLOCK_DETAILS               0x76768bed // pageBlockDetails
#define TL_PAGE_BLOCK_RELATED_ARTICLES      0x16115a96 // pageBlockRelatedArticles
#define TL_PAGE_BLOCK_MAP                   0xa44f3ef6 // pageBlockMap
#define TL_PAGE_BLOCK_ORDERED_LIST          0x9a8ae1e1 // pageBlockOrderedList
#define TL_PAGE_LIST_ORDERED_ITEM_TEXT      0x5e068047 // pageListOrderedItemText
#define TL_PAGE_BLOCK_TABLE                 0xbf4dea82 // pageBlockTable

// Constructors that were used by offsets.cpp but missing from the PR (values from schema.json)
#define TL_ACTION_CHAT_CREATE                        0xbd47cbad // messageActionChatCreate
#define TL_ACTION_CHAT_EDIT_TITLE                    0xb5a1ce5a // messageActionChatEditTitle
#define TL_ACTION_CHAT_EDIT_PHOTO                    0x7fcb13a8 // messageActionChatEditPhoto
#define TL_ACTION_CHAT_DELETE_PHOTO                  0x95e3fbef // messageActionChatDeletePhoto
#define TL_ACTION_CHAT_ADD_USER                      0x15cefd00 // messageActionChatAddUser
#define TL_ACTION_CHAT_DELETE_USER                   0xa43f30cc // messageActionChatDeleteUser
#define TL_ACTION_CHAT_JOINED_BY_LINK                0x031224c3 // messageActionChatJoinedByLink
#define TL_ACTION_CHANNEL_CREATE                     0x95d2ac92 // messageActionChannelCreate
#define TL_ACTION_CHAT_MIGRATE_TO                    0xe1037f92 // messageActionChatMigrateTo
#define TL_ACTION_CHANNEL_MIGRATE_FROM               0xea3948e9 // messageActionChannelMigrateFrom
#define TL_ACTION_PHONE_CALL                         0x80e11a7f // messageActionPhoneCall
#define TL_ACTION_CUSTOM_ACTION                      0xfae69f56 // messageActionCustomAction
#define TL_ACTION_SET_CHAT_THEME                     0xb91bbd3a // messageActionSetChatTheme
#define TL_ACTION_TOPIC_CREATE                       0x0d999256 // messageActionTopicCreate
#define TL_ACTION_TOPIC_EDIT                         0xc0944820 // messageActionTopicEdit
#define TL_ACTION_SET_CHAT_WALLPAPER                 0x5060a3f4 // messageActionSetChatWallPaper
#define TL_ATT_IMAGE_SIZE                            0x6c37c15c // documentAttributeImageSize
#define TL_ATT_STICKER                               0x6319d612 // documentAttributeSticker
#define TL_ATT_VIDEO                                 0x43c57c48 // documentAttributeVideo
#define TL_ATT_AUDIO                                 0x9852f9c6 // documentAttributeAudio
#define TL_ATT_FILENAME                              0x15590068 // documentAttributeFilename
#define TL_ATT_CUSTOM_EMOJI                          0xfd149899 // documentAttributeCustomEmoji
#define TL_CHAT_EMPTY                                0x29562865 // chatEmpty
#define TL_CHAT                                      0x41cbf256 // chat
#define TL_CHAT_FORBIDDEN                            0x6592a1a7 // chatForbidden
#define TL_CHANNEL                                   0x1c32b11c // channel
#define TL_CHANNEL_FORBIDDEN                         0x17d493d5 // channelForbidden
#define TL_CHAT_PHOTO                                0x1c6e1c11 // chatPhoto
#define TL_USER_PROFILE_PHOTO                        0x82d1f706 // userProfilePhoto
#define TL_MEDIA_PHOTO                               0xe216eb63 // messageMediaPhoto
#define TL_MEDIA_GEO                                 0x56e0d474 // messageMediaGeo
#define TL_MEDIA_CONTACT                             0x70322949 // messageMediaContact
#define TL_MEDIA_DOCUMENT                            0x52d8ccd9 // messageMediaDocument
#define TL_MEDIA_POLL                                0x773f4e66 // messageMediaPoll
#define TL_PHOTO_SIZE_PROGRESSIVE                    0xfa3efb95 // photoSizeProgressive

// Layer 225: new constructors
#define TL_INPUT_GROUP_CALL                          0xd8aa840f // inputGroupCall
#define TL_INPUT_GROUP_CALL_SLUG                     0xfe06823f // inputGroupCallSlug
#define TL_INPUT_GROUP_CALL_INVITE_MESSAGE           0x8c10603f // inputGroupCallInviteMessage
#define TL_INPUT_PEER_COLOR_COLLECTIBLE              0xb8ea86a9 // inputPeerColorCollectible
#define TL_PHONE_CALL_DISCARD_MIGRATE_CONFERENCE     0x9fbbf1f7 // phoneCallDiscardReasonMigrateConferenceCall
#define TL_INPUT_EMOJI_STATUS_COLLECTIBLE             0x07141dbf // inputEmojiStatusCollectible
#define TL_INPUT_REPLY_TO_MONO_FORUM                 0x69d66c45 // inputReplyToMonoForum
#define TL_STARS_AMOUNT                              0xbbb6b4a3 // starsAmount
#define TL_STARS_TON_AMOUNT                          0x74aee3e0 // starsTonAmount
#define TL_EMOJI_STATUS_COLLECTIBLE                  0x7184603b // emojiStatusCollectible
#define TL_PEER_COLOR                                0xb54b5acf // peerColor
#define TL_PEER_COLOR_COLLECTIBLE                    0xb9c0639a // peerColorCollectible
#define TL_ENTITY_FORMATTED_DATE                     0x904ac7c7 // messageEntityFormattedDate
#define TL_ENTITY_DIFF_REPLACE                       0xc6c1e5a7 // messageEntityDiffReplace
#define TL_MEDIA_AREA_STAR_GIFT                      0x5787686d // mediaAreaStarGift
#define TL_MEDIA_TODO                                0x8a53b014 // messageMediaToDo
#define TL_MEDIA_VIDEO_STREAM                        0xca5cab89 // messageMediaVideoStream
#define TL_WEB_PAGE_ATT_UNIQUE_STAR_GIFT             0xcf6f6db8 // webPageAttributeUniqueStarGift
#define TL_WEB_PAGE_ATT_STAR_GIFT_COLLECTION         0x31cad303 // webPageAttributeStarGiftCollection
#define TL_WEB_PAGE_ATT_STAR_GIFT_AUCTION            0x01c641c2 // webPageAttributeStarGiftAuction
#define TL_WEB_PAGE_ATT_AI_COMPOSE_TONE              0x7781fe18 // webPageAttributeAiComposeTone
#define TL_REQUEST_PEER_TYPE_CREATE_BOT              0x3e81e078 // requestPeerTypeCreateBot
#define TL_STAR_GIFT_UNIQUE                          0x85f0a9cd // starGiftUnique
#define TL_STAR_GIFT_ATT_RARITY                      0x36437737 // starGiftAttributeRarity
#define TL_CHAT_THEME                                0xc3dffc04 // chatTheme
#define TL_CHAT_THEME_UNIQUE_GIFT                    0x3458f9c8 // chatThemeUniqueGift
#define TL_POLL_ANSWER_INPUT                         0x199fed96 // inputPollAnswer
#define TL_SEND_MSG_UPLOAD_DOCUMENT                  0xaa0cd9e4 // sendMessageUploadDocumentAction
#define TL_SEND_MSG_TEXT_DRAFT                       0x376d975c // sendMessageTextDraftAction
#define TL_ACTION_PAID_MESSAGES_REFUNDED             0xac1f1fcd // messageActionPaidMessagesRefunded
#define TL_ACTION_PAID_MESSAGES_PRICE                0x84b88578 // messageActionPaidMessagesPrice
#define TL_ACTION_CONFERENCE_CALL                    0x2ffe2f7a // messageActionConferenceCall
#define TL_ACTION_TODO_COMPLETIONS                   0xcc7c5c89 // messageActionTodoCompletions
#define TL_ACTION_TODO_APPEND_TASKS                  0xc7edbc83 // messageActionTodoAppendTasks
#define TL_ACTION_SUGGESTED_POST_APPROVAL            0xee7a1596 // messageActionSuggestedPostApproval
#define TL_ACTION_SUGGESTED_POST_SUCCESS             0x95ddcf69 // messageActionSuggestedPostSuccess
#define TL_ACTION_SUGGESTED_POST_REFUND              0x69f916f8 // messageActionSuggestedPostRefund
#define TL_ACTION_GIFT_TON                           0xa8a3c699 // messageActionGiftTon
#define TL_ACTION_SUGGEST_BIRTHDAY                   0x2c8f2a25 // messageActionSuggestBirthday
#define TL_ACTION_STAR_GIFT_PURCHASE_OFFER           0x774278d4 // messageActionStarGiftPurchaseOffer
#define TL_ACTION_STAR_GIFT_PURCHASE_OFFER_DECLINED  0x73ada76b // messageActionStarGiftPurchaseOfferDeclined
#define TL_ACTION_NEW_CREATOR_PENDING                0xb07ed085 // messageActionNewCreatorPending
#define TL_ACTION_CHANGE_CREATOR                     0xe188503b // messageActionChangeCreator
#define TL_ACTION_NO_FORWARDS_TOGGLE                 0xbf7d6572 // messageActionNoForwardsToggle
#define TL_ACTION_NO_FORWARDS_REQUEST                0x3e2793ba // messageActionNoForwardsRequest
#define TL_ACTION_POLL_APPEND_ANSWER                 0x9da1cd6c // messageActionPollAppendAnswer
#define TL_ACTION_POLL_DELETE_ANSWER                 0x399674dc // messageActionPollDeleteAnswer
#define TL_ACTION_MANAGED_BOT_CREATED                0x16605e3e // messageActionManagedBotCreated

// MTProto service messages
#define TL_PING                                      0x7abe77ec // ping
#define TL_GET_FUTURE_SALTS                          0xb921bd04 // get_future_salts

// API methods used by helpers.cpp
#define TL_UPDATES_GET_CHANNEL_DIFFERENCE            0x03173d78 // updates.getChannelDifference
#define TL_CHANNELS_GET_FULL_CHANNEL                 0x08736a09 // channels.getFullChannel
#define TL_MESSAGES_READ_HISTORY                     0x0e306d3a // messages.readHistory
#define TL_MESSAGES_READ_MENTIONS                    0x36e5bf4d // messages.readMentions
#define TL_MESSAGES_GET_HISTORY                      0x4423e6c5 // messages.getHistory
#define TL_MESSAGES_SET_TYPING                       0x58943ee2 // messages.setTyping
#define TL_MESSAGES_GET_MESSAGES                     0x63c66506 // messages.getMessages
#define TL_ACCOUNT_UPDATE_STATUS                     0x6628562c // account.updateStatus
#define TL_MESSAGES_READ_REACTIONS                   0x9ec44f93 // messages.readReactions
#define TL_MESSAGES_GET_DIALOGS                      0xa0f4cb4f // messages.getDialogs
#define TL_CHANNELS_GET_MESSAGES                     0xad8c9a23 // channels.getMessages
#define TL_MESSAGES_GET_FULL_CHAT                    0xaeb00b34 // messages.getFullChat
#define TL_USERS_GET_FULL_USER                       0xb60f5918 // users.getFullUser
#define TL_UPLOAD_GET_FILE                           0xbe5335be // upload.getFile
#define TL_HELP_GET_CONFIG                           0xc4f9186b // help.getConfig
#define TL_CHANNELS_READ_HISTORY                     0xcc104937 // channels.readHistory
#define TL_MESSAGES_GET_CUSTOM_EMOJI_DOCUMENTS       0xd9ab0f54 // messages.getCustomEmojiDocuments
#define TL_UPDATES_GET_STATE                         0xedd4882a // updates.getState
#define TL_MESSAGES_GET_DIALOG_FILTERS               0xefd48c89 // messages.getDialogFilters

// Constructors used by helpers.cpp
#define TL_USER_STATUS_OFFLINE                       0x008c703f // userStatusOffline
#define TL_INPUT_MEDIA_UPLOADED_DOCUMENT             0x037c9330 // inputMediaUploadedDocument
#define TL_USER_STATUS_EMPTY                         0x09d05049 // userStatusEmpty
#define TL_VECTOR                                    0x1cb5c415 // vector
#define TL_USER                                      0x31774388 // user
#define TL_PEER_CHAT                                 0x36c6019a // peerChat
#define TL_INPUT_PEER_PHOTO_FILE_LOCATION            0x37257e99 // inputPeerPhotoFileLocation
#define TL_INPUT_PHOTO_FILE_LOCATION                 0x40181ffe // inputPhotoFileLocation
#define TL_ACTION_SCREENSHOT_TAKEN                   0x4792929b // messageActionScreenshotTaken
#define TL_REACTION_PAID                             0x523da4eb // reactionPaid
#define TL_USER_STATUS_LAST_WEEK                     0x541a1d1a // userStatusLastWeek
#define TL_PEER_USER                                 0x59511722 // peerUser
#define TL_USER_STATUS_LAST_MONTH                    0x65899777 // userStatusLastMonth
#define TL_REACTION_EMPTY                            0x79f5d419 // reactionEmpty
#define TL_MESSAGE_SERVICE                           0x7a800e0a // messageService
#define TL_USER_STATUS_RECENTLY                      0x7b197dc8 // userStatusRecently
#define TL_INPUT_MEDIA_UPLOADED_PHOTO                0x7d8375da // inputMediaUploadedPhoto
#define TL_INPUT_PEER_EMPTY                          0x7f3b18ea // inputPeerEmpty
#define TL_ACTION_PIN_MESSAGE                        0x94bd38ed // messageActionPinMessage
#define TL_CHANNEL_MESSAGES_FILTER_EMPTY             0x94d42ee7 // channelMessagesFilterEmpty
#define TL_BOOL_TRUE                                 0x997275b5 // boolTrue
#define TL_ACTION_HISTORY_CLEAR                      0x9fbab604 // messageActionHistoryClear
#define TL_INPUT_MESSAGE_ID                          0xa676a322 // inputMessageID
#define TL_INPUT_DOCUMENT_FILE_LOCATION              0xbad07584 // inputDocumentFileLocation
#define TL_BOOL_FALSE                                0xbc799737 // boolFalse
#define TL_USER_STATUS_ONLINE                        0xedb93949 // userStatusOnline
#define TL_INPUT_FILE                                0xf52ff27f // inputFile
#define TL_INPUT_FILE_BIG                            0xfa4f0bb5 // inputFileBig


// Constructors used by message.cpp
#define TL_MESSAGE_EMPTY                             0x90a6ca84 // messageEmpty
#define TL_PEER_CHANNEL                              0xa2a5371e // peerChannel
#define TL_ATT_ANIMATED                              0x11b58939 // documentAttributeAnimated


// Constructors used by telegacy.cpp
#define TL_MSG_CONTAINER                             0x73f1f8dc // msg_container
#define TL_REQ_PQ_MULTI                              0xbe7e8ef1 // req_pq_multi
#define TL_P_Q_INNER_DATA_DC                         0xa9f55f95 // p_q_inner_data_dc
#define TL_REQ_DH_PARAMS                             0xd712e4be // req_DH_params
#define TL_CLIENT_DH_INNER_DATA                      0x6643b654 // client_DH_inner_data
#define TL_SET_CLIENT_DH_PARAMS                      0xf5045f1f // set_client_DH_params
#define TL_AUTH_EXPORT_AUTHORIZATION                 0xe5bfffcd // auth.exportAuthorization
#define TL_AUTH_LOG_OUT                              0x3e72ba19 // auth.logOut
#define TL_UPLOAD_SAVE_FILE_PART                     0xb304a621 // upload.saveFilePart
#define TL_UPLOAD_SAVE_BIG_FILE_PART                 0xde7b673d // upload.saveBigFilePart
#define TL_MESSAGES_SEND_MESSAGE                     0x545cd15a // messages.sendMessage
#define TL_MESSAGES_SEND_MEDIA                       0x0330e77f // messages.sendMedia
#define TL_MESSAGES_EDIT_MESSAGE                     0x51e842e1 // messages.editMessage
#define TL_MESSAGES_FORWARD_MESSAGES                 0x13704a7c // messages.forwardMessages
#define TL_MESSAGES_UPLOAD_MEDIA                     0x14967978 // messages.uploadMedia
#define TL_MESSAGES_SEND_MULTI_MEDIA                 0x1bf89d74 // messages.sendMultiMedia
#define TL_INPUT_SINGLE_MEDIA                        0x1cc6e91f // inputSingleMedia
#define TL_MESSAGES_DELETE_MESSAGES                  0xe58e95d2 // messages.deleteMessages
#define TL_MESSAGES_SET_CHAT_THEME                   0x081202c9 // messages.setChatTheme
#define TL_INPUT_CHAT_THEME_EMPTY                    0x83268483 // inputChatThemeEmpty
#define TL_INPUT_CHAT_THEME                          0xc93de95c // inputChatTheme
#define TL_ACCOUNT_UPDATE_NOTIFY_SETTINGS            0x84be5b93 // account.updateNotifySettings
#define TL_INPUT_NOTIFY_USERS                        0x193b4417 // inputNotifyUsers
#define TL_INPUT_NOTIFY_CHATS                        0x4a95e84e // inputNotifyChats
#define TL_INPUT_NOTIFY_BROADCASTS                   0xb1db7c7e // inputNotifyBroadcasts
#define TL_INPUT_NOTIFY_PEER                         0xb8bc5b0c // inputNotifyPeer
#define TL_INPUT_PEER_NOTIFY_SETTINGS                0xcacb6ae2 // inputPeerNotifySettings
#define TL_SEND_MSG_CANCEL                           0xfd5ec8f5 // sendMessageCancelAction


// Constructors used by procs.cpp
#define TL_ACCOUNT_UPDATE_PROFILE                    0x78515775 // account.updateProfile
#define TL_ACCOUNT_UPDATE_USERNAME                   0x3e0bdd7c // account.updateUsername
#define TL_BIRTHDAY                                  0x6c8e1e06 // birthday
#define TL_ACCOUNT_UPDATE_BIRTHDAY                   0xcc6e0c11 // account.updateBirthday
#define TL_MESSAGES_EDIT_CHAT_TITLE                  0x73783ffd // messages.editChatTitle
#define TL_CHANNELS_EDIT_TITLE                       0x566decd0 // channels.editTitle
#define TL_MESSAGES_EDIT_CHAT_ABOUT                  0xdef60797 // messages.editChatAbout
#define TL_CHANNELS_UPDATE_USERNAME                  0x3514b3de // channels.updateUsername
#define TL_MESSAGES_EDIT_CHAT_PHOTO                  0x35ddd674 // messages.editChatPhoto
#define TL_CHANNELS_EDIT_PHOTO                       0xf12e57c9 // channels.editPhoto
#define TL_INPUT_CHAT_UPLOADED_PHOTO                 0xbdcdaec0 // inputChatUploadedPhoto
#define TL_PHOTOS_UPLOAD_PROFILE_PHOTO               0x0388a3b5 // photos.uploadProfilePhoto
#define TL_SEND_MSG_TYPING                           0x16bf744e // sendMessageTypingAction
#define TL_SEND_MSG_RECORD_AUDIO                     0xd52f73f7 // sendMessageRecordAudioAction
#define TL_MESSAGES_SEND_REACTION                    0xd30d78d4 // messages.sendReaction
#define TL_ACCOUNT_GET_PASSWORD                      0x548a30f5 // account.getPassword
#define TL_AUTH_SEND_CODE                            0xa677244f // auth.sendCode
#define TL_CODE_SETTINGS                             0xad253d78 // codeSettings
#define TL_AUTH_SIGN_IN                              0x8d52a951 // auth.signIn
#define TL_AUTH_EXPORT_LOGIN_TOKEN                   0xb7e085fe // auth.exportLoginToken

// Constructors used by response.cpp
#define TL_LAYER                                     225 // API layer sent in invokeWithLayer
#define TL_NEW_SESSION_CREATED                       0x9ec20908 // new_session_created
#define TL_PONG                                      0x347773c5 // pong
#define TL_INVOKE_WITH_LAYER                         0xda9b0d0d // invokeWithLayer
#define TL_INIT_CONNECTION                           0xc1cd5ea9 // initConnection
#define TL_AUTH_IMPORT_LOGIN_TOKEN                   0x95ac5ce4 // auth.importLoginToken
#define TL_CONFIG                                    0xcc1a241e // config
#define TL_AUTH_SENT_CODE                            0x5e002502 // auth.sentCode
#define TL_ACCOUNT_PASSWORD                          0x957b50fb // account.password
#define TL_AUTH_CHECK_PASSWORD                       0xd18b4d16 // auth.checkPassword
#define TL_INPUT_CHECK_PASSWORD_SRP                  0xd27ff082 // inputCheckPasswordSRP
#define TL_AUTH_LOGIN_TOKEN_SUCCESS                  0x390d5c5e // auth.loginTokenSuccess
#define TL_AUTH_AUTHORIZATION                        0x2ea2c0d4 // auth.authorization
#define TL_AUTH_EXPORTED_AUTHORIZATION               0xb434e2b8 // auth.exportedAuthorization
#define TL_AUTH_IMPORT_AUTHORIZATION                 0xa57a7dad // auth.importAuthorization
#define TL_AUTH_LOGGED_OUT                           0xc3a2835f // auth.loggedOut
#define TL_BAD_SERVER_SALT                           0xedab447b // bad_server_salt
#define TL_BAD_MSG_NOTIFICATION                      0xa7eff811 // bad_msg_notification
#define TL_RPC_RESULT                                0xf35c6d01 // rpc_result
#define TL_RPC_ERROR                                 0x2144ca19 // rpc_error
#define TL_AUTH_LOGIN_TOKEN_MIGRATE_TO               0x068e9916 // auth.loginTokenMigrateTo
#define TL_GZIP_PACKED                               0x3072cfa1 // gzip_packed
#define TL_FUTURE_SALTS                              0xae500895 // future_salts
#define TL_UPDATES_GET_DIFFERENCE                    0x19c2f763 // updates.getDifference
#define TL_USERS_GET_USERS                           0x0d91a548 // users.getUsers
#define TL_INPUT_USER_SELF                           0xf7c1b13f // inputUserSelf
#define TL_MESSAGES_GET_AVAILABLE_REACTIONS          0x18dea0ac // messages.getAvailableReactions
#define TL_ACCOUNT_GET_CHAT_THEMES                   0xd638de89 // account.getChatThemes
#define TL_ACCOUNT_GET_NOTIFY_SETTINGS               0x12b3ad31 // account.getNotifySettings
#define TL_PEER_NOTIFY_SETTINGS                      0x99622c0c // peerNotifySettings
#define TL_UPDATES_STATE                             0xa56c2a3e // updates.state
#define TL_UPDATES_DIFFERENCE_SLICE                  0xa8fb1981 // updates.differenceSlice
#define TL_UPDATES_CHANNEL_DIFFERENCE                0x2064674e // updates.channelDifference
#define TL_UPDATES_DIFFERENCE                        0x00f49ca0 // updates.difference
#define TL_UPDATES_CHANNEL_DIFFERENCE_TOO_LONG       0xa4bcc6fe // updates.channelDifferenceTooLong
#define TL_UPDATES_DIFFERENCE_EMPTY                  0x5d75a138 // updates.differenceEmpty
#define TL_UPDATES_CHANNEL_DIFFERENCE_EMPTY          0x3e11affb // updates.channelDifferenceEmpty
#define TL_UPDATES_COMBINED                          0x725b04c3 // updatesCombined
#define TL_UPDATES                                   0x74ae4240 // updates
#define TL_UPDATE_SHORT                              0x78d4dec1 // updateShort
#define TL_UPDATE_SHORT_MESSAGE                      0x313bc7f8 // updateShortMessage
#define TL_UPDATE_SHORT_CHAT_MESSAGE                 0x4d6deea5 // updateShortChatMessage
#define TL_UPDATE_SHORT_SENT_MESSAGE                 0x9015e101 // updateShortSentMessage
#define TL_UPDATES_TOO_LONG                          0xe317af7e // updatesTooLong
#define TL_MESSAGES_AFFECTED_MESSAGES                0x84d19185 // messages.affectedMessages
#define TL_MESSAGES_DIALOGS_SLICE                    0x71e094f3 // messages.dialogsSlice
#define TL_MESSAGES_DIALOGS                          0x15ba6c40 // messages.dialogs
#define TL_MESSAGES_DIALOGS_NOT_MODIFIED             0xf0e3e596 // messages.dialogsNotModified
#define TL_DIALOG                                    0xfc89f7f3 // dialog
#define TL_MESSAGE                                   0x95ef6f2b // message
#define TL_MESSAGES_DIALOG_FILTERS                   0x2ad93719 // messages.dialogFilters
#define TL_DIALOG_FILTER                             0xaa472651 // dialogFilter
#define TL_DIALOG_FILTER_CHATLIST                    0x96537bd7 // dialogFilterChatlist
#define TL_RECEIVED_NOTIFY_MESSAGE                   0xa384b779 // receivedNotifyMessage
#define TL_DOCUMENT                                  0x8fd4c4d8 // document
#define TL_USERS_USER_FULL                           0x3b6d152e // users.userFull
#define TL_BUSINESS_AWAY_MESSAGE_SCHEDULE_CUSTOM     0xcc4d9ecc // businessAwayMessageScheduleCustom
#define TL_MESSAGES_CHAT_FULL                        0xe5d7d19c // messages.chatFull
#define TL_CHAT_FULL                                 0x2633421b // chatFull
#define TL_CHAT_PARTICIPANT_CREATOR                  0xe1f867b8 // chatParticipantCreator
#define TL_CHANNEL_FULL                              0xe4e0b29d // channelFull
#define TL_CHANNEL_LOCATION                          0x209b82db // channelLocation
#define TL_MESSAGES_MESSAGES_SLICE                   0x5f206716 // messages.messagesSlice
#define TL_MESSAGES_CHANNEL_MESSAGES                 0xc776ba4e // messages.channelMessages
#define TL_MESSAGES_MESSAGES                         0x1d73e7ea // messages.messages
#define TL_MESSAGES_AFFECTED_HISTORY                 0xb45c69d1 // messages.affectedHistory
#define TL_AUTH_LOGIN_TOKEN                          0x629f1980 // auth.loginToken
#define TL_UPLOAD_FILE                               0x096a18d5 // upload.file
#define TL_INPUT_MEDIA_PHOTO                         0xe3af4434 // inputMediaPhoto
#define TL_INPUT_MEDIA_DOCUMENT                      0xa8763ab5 // inputMediaDocument
#define TL_INPUT_PHOTO                               0x3bb3b94a // inputPhoto
#define TL_INPUT_DOCUMENT                            0x1abfb575 // inputDocument
#define TL_MESSAGES_AVAILABLE_REACTIONS              0x768e3aad // messages.availableReactions
#define TL_ACCOUNT_THEMES                            0x9a3d8c6d // account.themes
#define TL_BASE_THEME_CLASSIC                        0xc3a12462 // baseThemeClassic
#define TL_BASE_THEME_DAY                            0xfbd81688 // baseThemeDay
#define TL_MESSAGES_AVAILABLE_REACTIONS_NOT_MODIFIED 0x9f071957 // messages.availableReactionsNotModified
#define TL_ACCOUNT_THEMES_NOT_MODIFIED               0xf41eb622 // account.themesNotModified
#define TL_PHOTOS_PHOTO                              0x20212ca8 // photos.photo
#define TL_MSG_DETAILED_INFO                         0x276d3ec6 // msg_detailed_info
#define TL_MSGS_ACK                                  0x62d6b459 // msgs_ack
#define TL_UPDATE_USER_TYPING                        0x2a17bf5c // updateUserTyping
#define TL_UPDATE_CHAT_USER_TYPING                   0x83487af0 // updateChatUserTyping
#define TL_UPDATE_CHANNEL_USER_TYPING                0x8c88c923 // updateChannelUserTyping
#define TL_SEND_MSG_RECORD_VIDEO                     0xa187d66f // sendMessageRecordVideoAction
#define TL_SEND_MSG_RECORD_ROUND                     0x88f27fbc // sendMessageRecordRoundAction
#define TL_SEND_MSG_CHOOSE_STICKER                   0xb05ac6b1 // sendMessageChooseStickerAction
#define TL_UPDATE_USER_STATUS                        0xe5bdf8de // updateUserStatus
#define TL_UPDATE_READ_CHANNEL_OUTBOX                0xb75f99a9 // updateReadChannelOutbox
#define TL_UPDATE_READ_HISTORY_OUTBOX                0x2f2f21bf // updateReadHistoryOutbox
#define TL_UPDATE_READ_CHANNEL_INBOX                 0x922e6e10 // updateReadChannelInbox
#define TL_UPDATE_READ_HISTORY_INBOX                 0x9e84bc99 // updateReadHistoryInbox
#define TL_UPDATE_CHAT_PARTICIPANTS                  0x07761198 // updateChatParticipants
#define TL_CHAT_PARTICIPANTS                         0x3cbc93f8 // chatParticipants
#define TL_UPDATE_EDIT_MESSAGE                       0xe40370a3 // updateEditMessage
#define TL_UPDATE_EDIT_CHANNEL_MESSAGE               0x1b3f4df7 // updateEditChannelMessage
#define TL_UPDATE_CHANNEL_MESSAGE_VIEWS              0xf226ac08 // updateChannelMessageViews
#define TL_UPDATE_MESSAGE_REACTIONS                  0x1e297bfa // updateMessageReactions
#define TL_UPDATE_DELETE_MESSAGES                    0xa20db0e5 // updateDeleteMessages
#define TL_UPDATE_CHAT_DEFAULT_BANNED_RIGHTS         0x54c01850 // updateChatDefaultBannedRights
#define TL_UPDATE_USER_NAME                          0xa7848924 // updateUserName
#define TL_UPDATE_NEW_MESSAGE                        0x1f2b0afd // updateNewMessage
#define TL_UPDATE_NEW_CHANNEL_MESSAGE                0x62ba04d9 // updateNewChannelMessage
#define TL_UPDATE_DIALOG_FILTER                      0x26ffde7d // updateDialogFilter
#define TL_UPDATE_DIALOG_FILTER_ORDER                0xa5d72105 // updateDialogFilterOrder
#define TL_UPDATE_CHAT                               0xf89a6a4e // updateChat
#define TL_UPDATE_CHANNEL                            0x635b4c09 // updateChannel
#define TL_UPDATE_USER                               0x20529438 // updateUser
#define TL_UPDATE_LOGIN_TOKEN                        0x564fe691 // updateLoginToken
#define TL_UPDATE_DC_OPTIONS                         0x8e5e9873 // updateDcOptions
#define TL_UPDATE_NOTIFY_SETTINGS                    0xbec268ef // updateNotifySettings
#define TL_NOTIFY_PEER                               0x9fd40bd8 // notifyPeer
#define TL_NOTIFY_USERS                              0xb4c83b4c // notifyUsers
#define TL_NOTIFY_CHATS                              0xc007cec3 // notifyChats
#define TL_NOTIFY_BROADCASTS                         0xd612e8ef // notifyBroadcasts
#define TL_UPDATE_CHANNEL_TOO_LONG                   0x108d941f // updateChannelTooLong
#define TL_UPDATE_PTS_CHANGED                        0x3354678f // updatePtsChanged
#define TL_UPDATE_MESSAGE_ID                         0x4e90bfd6 // updateMessageID
#define TL_AUTH_SENT_CODE_TYPE_APP                   0x3dbb5986 // auth.sentCodeTypeApp
#define TL_AUTH_SENT_CODE_TYPE_SMS                   0xc000bba2 // auth.sentCodeTypeSms
#define TL_AUTH_SENT_CODE_TYPE_CALL                  0x5353e5a7 // auth.sentCodeTypeCall
#define TL_AUTH_SENT_CODE_TYPE_FLASH_CALL            0xab03c6d9 // auth.sentCodeTypeFlashCall
#define TL_AUTH_SENT_CODE_TYPE_MISSED_CALL           0x82006484 // auth.sentCodeTypeMissedCall
#define TL_AUTH_SENT_CODE_TYPE_EMAIL_CODE            0xf450f59b // auth.sentCodeTypeEmailCode
#define TL_AUTH_SENT_CODE_TYPE_SET_UP_EMAIL_REQUIRED 0xa5491dea // auth.sentCodeTypeSetUpEmailRequired
#define TL_AUTH_SENT_CODE_TYPE_FRAGMENT_SMS          0xd9565c39 // auth.sentCodeTypeFragmentSms
#define TL_AUTH_SENT_CODE_TYPE_FIREBASE_SMS          0x009fd736 // auth.sentCodeTypeFirebaseSms
#define TL_AUTH_SENT_CODE_TYPE_SMS_WORD              0xa416ac81 // auth.sentCodeTypeSmsWord
#define TL_AUTH_SENT_CODE_TYPE_SMS_PHRASE            0xb37794af // auth.sentCodeTypeSmsPhrase

// Constructors used by offsets.cpp (InputMedia)
#define TL_INPUT_MEDIA_EMPTY                         0x9664f57f // inputMediaEmpty
#define TL_INPUT_MEDIA_GEO_POINT                     0xf9c44144 // inputMediaGeoPoint
#define TL_INPUT_MEDIA_CONTACT                       0xf8ab7dfb // inputMediaContact
#define TL_INPUT_MEDIA_VENUE                         0xc13d1c11 // inputMediaVenue
#define TL_INPUT_MEDIA_PHOTO_EXTERNAL                0xe5bbfe1a // inputMediaPhotoExternal
#define TL_INPUT_MEDIA_DOCUMENT_EXTERNAL             0x779600f9 // inputMediaDocumentExternal
#define TL_INPUT_MEDIA_GAME                          0xd33f43f3 // inputMediaGame
#define TL_INPUT_MEDIA_INVOICE                       0x405fef0d // inputMediaInvoice
#define TL_INPUT_MEDIA_GEO_LIVE                      0x971fa843 // inputMediaGeoLive
#define TL_INPUT_MEDIA_POLL                          0x883a4108 // inputMediaPoll
#define TL_INPUT_MEDIA_DICE                          0xe66fbf7b // inputMediaDice
#define TL_INPUT_MEDIA_STORY                         0x89fdd778 // inputMediaStory
#define TL_INPUT_MEDIA_WEB_PAGE                      0xc21b8849 // inputMediaWebPage
#define TL_INPUT_MEDIA_PAID_MEDIA                    0xc4103386 // inputMediaPaidMedia
#define TL_INPUT_MEDIA_TODO                          0x9fc55fde // inputMediaTodo
#define TL_INPUT_MEDIA_STAKE_DICE                    0xf3a9244a // inputMediaStakeDice
#define TL_INPUT_FILE_STORY_DOCUMENT                 0x62dc8b48 // inputFileStoryDocument
#define TL_INPUT_GEO_POINT                           0x48222faf // inputGeoPoint
#define TL_INPUT_GAME_ID                             0x032c3e77 // inputGameID
#define TL_INPUT_GAME_SHORT_NAME                     0xc331e80a // inputGameShortName
