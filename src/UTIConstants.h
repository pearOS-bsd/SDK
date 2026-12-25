/* Data observed on macOS 26.7.2: the exported constants of UniformTypeIdentifiers.framework with their identifiers, and the
 * identifier of every constant index (-[UTType _constantIndex], written by UTType's coders). */
#define UT_CONSTANTS(X) \
	X(UTType3DContent, "public.3d-content") \
	X(UTTypeAHAP, "com.apple.haptics.ahap") \
	X(UTTypeAIFF, "public.aiff-audio") \
	X(UTTypeARReferenceObject, "com.apple.arobject") \
	X(UTTypeAVI, "public.avi") \
	X(UTTypeAliasFile, "com.apple.alias-file") \
	X(UTTypeAppleArchive, "com.apple.archive") \
	X(UTTypeAppleProtectedMPEG4Audio, "com.apple.protected-mpeg-4-audio") \
	X(UTTypeAppleProtectedMPEG4Video, "com.apple.protected-mpeg-4-video") \
	X(UTTypeAppleScript, "com.apple.applescript.text") \
	X(UTTypeApplication, "com.apple.application") \
	X(UTTypeApplicationBundle, "com.apple.application-bundle") \
	X(UTTypeApplicationExtension, "com.apple.application-and-system-extension") \
	X(UTTypeArchive, "public.archive") \
	X(UTTypeAssemblyLanguageSource, "public.assembly-source") \
	X(UTTypeAudio, "public.audio") \
	X(UTTypeAudiovisualContent, "public.audiovisual-content") \
	X(UTTypeBMP, "com.microsoft.bmp") \
	X(UTTypeBZ2, "public.bzip2-archive") \
	X(UTTypeBinaryPropertyList, "com.apple.binary-property-list") \
	X(UTTypeBookmark, "public.bookmark") \
	X(UTTypeBundle, "com.apple.bundle") \
	X(UTTypeCHeader, "public.c-header") \
	X(UTTypeCPlusPlusHeader, "public.c-plus-plus-header") \
	X(UTTypeCPlusPlusSource, "public.c-plus-plus-source") \
	X(UTTypeCSS, "public.css") \
	X(UTTypeCSource, "public.c-source") \
	X(UTTypeCalendarEvent, "public.calendar-event") \
	X(UTTypeCommaSeparatedText, "public.comma-separated-values-text") \
	X(UTTypeCompositeContent, "public.composite-content") \
	X(UTTypeContact, "public.contact") \
	X(UTTypeContent, "public.content") \
	X(UTTypeDNG, "com.adobe.raw-image") \
	X(UTTypeData, "public.data") \
	X(UTTypeDatabase, "public.database") \
	X(UTTypeDelimitedText, "public.delimited-values-text") \
	X(UTTypeDirectory, "public.directory") \
	X(UTTypeDiskImage, "public.disk-image") \
	X(UTTypeEPUB, "org.idpf.epub-container") \
	X(UTTypeEXE, "com.microsoft.windows-executable") \
	X(UTTypeEXR, "com.ilm.openexr-image") \
	X(UTTypeEmailMessage, "public.email-message") \
	X(UTTypeExecutable, "public.executable") \
	X(UTTypeFileURL, "public.file-url") \
	X(UTTypeFlatRTFD, "com.apple.flat-rtfd") \
	X(UTTypeFolder, "public.folder") \
	X(UTTypeFont, "public.font") \
	X(UTTypeFramework, "com.apple.framework") \
	X(UTTypeGIF, "com.compuserve.gif") \
	X(UTTypeGZIP, "org.gnu.gnu-zip-archive") \
	X(UTTypeGeoJSON, "public.geojson") \
	X(UTTypeHEIC, "public.heic") \
	X(UTTypeHEICS, "public.heics") \
	X(UTTypeHEIF, "public.heif") \
	X(UTTypeHTML, "public.html") \
	X(UTTypeICNS, "com.apple.icns") \
	X(UTTypeICO, "com.microsoft.ico") \
	X(UTTypeImage, "public.image") \
	X(UTTypeInternetLocation, "com.apple.internet-location") \
	X(UTTypeInternetShortcut, "com.microsoft.internet-shortcut") \
	X(UTTypeItem, "public.item") \
	X(UTTypeJPEG, "public.jpeg") \
	X(UTTypeJPEGXL, "public.jpeg-xl") \
	X(UTTypeJSON, "public.json") \
	X(UTTypeJavaScript, "com.netscape.javascript-source") \
	X(UTTypeLinkPresentationMetadata, "com.apple.linkpresentation.metadata") \
	X(UTTypeLivePhoto, "com.apple.live-photo") \
	X(UTTypeLog, "public.log") \
	X(UTTypeM3UPlaylist, "public.m3u-playlist") \
	X(UTTypeMIDI, "public.midi-audio") \
	X(UTTypeMP3, "public.mp3") \
	X(UTTypeMPEG, "public.mpeg") \
	X(UTTypeMPEG2TransportStream, "public.mpeg-2-transport-stream") \
	X(UTTypeMPEG2Video, "public.mpeg-2-video") \
	X(UTTypeMPEG4Audio, "public.mpeg-4-audio") \
	X(UTTypeMPEG4Movie, "public.mpeg-4") \
	X(UTTypeMakefile, "public.make-source") \
	X(UTTypeMessage, "public.message") \
	X(UTTypeMountPoint, "com.apple.mount-point") \
	X(UTTypeMovie, "public.movie") \
	X(UTTypeOSAScript, "com.apple.applescript.script") \
	X(UTTypeOSAScriptBundle, "com.apple.applescript.script-bundle") \
	X(UTTypeObjectiveCPlusPlusSource, "public.objective-c-plus-plus-source") \
	X(UTTypeObjectiveCSource, "public.objective-c-source") \
	X(UTTypePDF, "com.adobe.pdf") \
	X(UTTypePHPScript, "public.php-script") \
	X(UTTypePKCS12, "com.rsa.pkcs-12") \
	X(UTTypePNG, "public.png") \
	X(UTTypePackage, "com.apple.package") \
	X(UTTypePerlScript, "public.perl-script") \
	X(UTTypePlainText, "public.plain-text") \
	X(UTTypePlaylist, "public.playlist") \
	X(UTTypePluginBundle, "com.apple.plugin") \
	X(UTTypePresentation, "public.presentation") \
	X(UTTypePropertyList, "com.apple.property-list") \
	X(UTTypePythonScript, "public.python-script") \
	X(UTTypeQuickLookGenerator, "com.apple.quicklook-generator") \
	X(UTTypeQuickTimeMovie, "com.apple.quicktime-movie") \
	X(UTTypeRAWImage, "public.camera-raw-image") \
	X(UTTypeRTF, "public.rtf") \
	X(UTTypeRTFD, "com.apple.rtfd") \
	X(UTTypeRealityFile, "com.apple.reality") \
	X(UTTypeResolvable, "com.apple.resolvable") \
	X(UTTypeRubyScript, "public.ruby-script") \
	X(UTTypeSVG, "public.svg-image") \
	X(UTTypeSceneKitScene, "com.apple.scenekit.scene") \
	X(UTTypeScript, "public.script") \
	X(UTTypeShellScript, "public.shell-script") \
	X(UTTypeSourceCode, "public.source-code") \
	X(UTTypeSpotlightImporter, "com.apple.metadata-importer") \
	X(UTTypeSpreadsheet, "public.spreadsheet") \
	X(UTTypeSwiftSource, "public.swift-source") \
	X(UTTypeSymbolicLink, "public.symlink") \
	X(UTTypeSystemPreferencesPane, "com.apple.systempreference.prefpane") \
	X(UTTypeTIFF, "public.tiff") \
	X(UTTypeTabSeparatedText, "public.tab-separated-values-text") \
	X(UTTypeTarArchive, "public.tar-archive") \
	X(UTTypeText, "public.text") \
	X(UTTypeToDoItem, "public.to-do-item") \
	X(UTTypeURL, "public.url") \
	X(UTTypeURLBookmarkData, "com.apple.bookmark") \
	X(UTTypeUSD, "com.pixar.universal-scene-description") \
	X(UTTypeUSDZ, "com.pixar.universal-scene-description-mobile") \
	X(UTTypeUTF16ExternalPlainText, "public.utf16-external-plain-text") \
	X(UTTypeUTF16PlainText, "public.utf16-plain-text") \
	X(UTTypeUTF8PlainText, "public.utf8-plain-text") \
	X(UTTypeUTF8TabSeparatedText, "public.utf8-tab-separated-values-text") \
	X(UTTypeUnixExecutable, "public.unix-executable") \
	X(UTTypeVCard, "public.vcard") \
	X(UTTypeVideo, "public.video") \
	X(UTTypeVolume, "public.volume") \
	X(UTTypeWAV, "com.microsoft.waveform-audio") \
	X(UTTypeWebArchive, "com.apple.webarchive") \
	X(UTTypeWebP, "org.webmproject.webp") \
	X(UTTypeX509Certificate, "public.x509-certificate") \
	X(UTTypeXML, "public.xml") \
	X(UTTypeXMLPropertyList, "com.apple.xml-property-list") \
	X(UTTypeXPCService, "com.apple.xpc-service") \
	X(UTTypeYAML, "public.yaml") \
	X(UTTypeZIP, "public.zip-archive") \
	X(_UTTypeAppCategory, "public.app-category") \
	X(_UTTypeAppCategoryActionGames, "public.app-category.action-games") \
	X(_UTTypeAppCategoryAdventureGames, "public.app-category.adventure-games") \
	X(_UTTypeAppCategoryArcadeGames, "public.app-category.arcade-games") \
	X(_UTTypeAppCategoryBoardGames, "public.app-category.board-games") \
	X(_UTTypeAppCategoryBookmarks, "public.app-category.bookmarks") \
	X(_UTTypeAppCategoryBooks, "public.app-category.books") \
	X(_UTTypeAppCategoryBusiness, "public.app-category.business") \
	X(_UTTypeAppCategoryCardGames, "public.app-category.card-games") \
	X(_UTTypeAppCategoryCasinoGames, "public.app-category.casino-games") \
	X(_UTTypeAppCategoryDeveloperTools, "public.app-category.developer-tools") \
	X(_UTTypeAppCategoryDiceGames, "public.app-category.dice-games") \
	X(_UTTypeAppCategoryEducation, "public.app-category.education") \
	X(_UTTypeAppCategoryEducationalGames, "public.app-category.educational-games") \
	X(_UTTypeAppCategoryEntertainment, "public.app-category.entertainment") \
	X(_UTTypeAppCategoryFamilyGames, "public.app-category.family-games") \
	X(_UTTypeAppCategoryFinance, "public.app-category.finance") \
	X(_UTTypeAppCategoryFoodAndDrink, "public.app-category.food-and-drink") \
	X(_UTTypeAppCategoryGames, "public.app-category.games") \
	X(_UTTypeAppCategoryGraphicsDesign, "public.app-category.graphics-design") \
	X(_UTTypeAppCategoryHealthcareFitness, "public.app-category.healthcare-fitness") \
	X(_UTTypeAppCategoryKidsGames, "public.app-category.kids-games") \
	X(_UTTypeAppCategoryLifestyle, "public.app-category.lifestyle") \
	X(_UTTypeAppCategoryMagazinesAndNewspapers, "public.app-category.magazines-and-newspapers") \
	X(_UTTypeAppCategoryMedical, "public.app-category.medical") \
	X(_UTTypeAppCategoryMusic, "public.app-category.music") \
	X(_UTTypeAppCategoryMusicGames, "public.app-category.music-games") \
	X(_UTTypeAppCategoryNavigation, "public.app-category.navigation") \
	X(_UTTypeAppCategoryNews, "public.app-category.news") \
	X(_UTTypeAppCategoryPhotoAndVideo, "public.app-category.photography-and-video") \
	X(_UTTypeAppCategoryPhotography, "public.app-category.photography") \
	X(_UTTypeAppCategoryProductivity, "public.app-category.productivity") \
	X(_UTTypeAppCategoryPuzzleGames, "public.app-category.puzzle-games") \
	X(_UTTypeAppCategoryRacingGames, "public.app-category.racing-games") \
	X(_UTTypeAppCategoryReference, "public.app-category.reference") \
	X(_UTTypeAppCategoryRolePlayingGames, "public.app-category.role-playing-games") \
	X(_UTTypeAppCategoryShopping, "public.app-category.shopping") \
	X(_UTTypeAppCategorySimulationGames, "public.app-category.simulation-games") \
	X(_UTTypeAppCategorySocialNetworking, "public.app-category.social-networking") \
	X(_UTTypeAppCategorySports, "public.app-category.sports") \
	X(_UTTypeAppCategorySportsGames, "public.app-category.sports-games") \
	X(_UTTypeAppCategoryStrategyGames, "public.app-category.strategy-games") \
	X(_UTTypeAppCategoryTravel, "public.app-category.travel") \
	X(_UTTypeAppCategoryTriviaGames, "public.app-category.trivia-games") \
	X(_UTTypeAppCategoryUtilities, "public.app-category.utilities") \
	X(_UTTypeAppCategoryVideo, "public.app-category.video") \
	X(_UTTypeAppCategoryWeather, "public.app-category.weather") \
	X(_UTTypeAppCategoryWordGames, "public.app-category.word-games") \
	X(_UTTypeAppleDevice, "com.apple.device") \
	X(_UTTypeAppleEncryptedArchive, "com.apple.encrypted-archive") \
	X(_UTTypeAppleTV, "com.apple.apple-tv") \
	X(_UTTypeAppleVisionPro, "com.apple.visionpro") \
	X(_UTTypeAppleWatch, "com.apple.watch") \
	X(_UTTypeApplicationsFolder, "com.apple.applications-folder") \
	X(_UTTypeBlockSpecial, "public.block-special") \
	X(_UTTypeCharacterSpecial, "public.character-special") \
	X(_UTTypeComputer, "public.computer") \
	X(_UTTypeDataContainer, "com.apple.data-container") \
	X(_UTTypeDevice, "public.device") \
	X(_UTTypeDisplay, "public.display") \
	X(_UTTypeDropFolder, "com.apple.drop-folder") \
	X(_UTTypeGenericPC, "public.generic-pc") \
	X(_UTTypeHEIFStandard, "public.heif-standard") \
	X(_UTTypeHomePod, "com.apple.homepod") \
	X(_UTTypeLibraryFolder, "com.apple.library-folder") \
	X(_UTTypeMXIFile, "com.apple.mxi.file") \
	X(_UTTypeMac, "com.apple.mac") \
	X(_UTTypeMacBook, "com.apple.macbook") \
	X(_UTTypeMacBookAir, "com.apple.macbookair") \
	X(_UTTypeMacBookPro, "com.apple.macbookpro") \
	X(_UTTypeMacLaptop, "com.apple.mac.laptop") \
	X(_UTTypeMacMini, "com.apple.macmini") \
	X(_UTTypeMacPro, "com.apple.macpro") \
	X(_UTTypeNamedPipeOrFIFO, "public.named-pipe") \
	X(_UTTypeNetworkNeighborhood, "com.apple.network-neighborhood") \
	X(_UTTypePassBundle, "com.apple.pkpass") \
	X(_UTTypePassData, "com.apple.pkpass-data") \
	X(_UTTypePassesData, "com.apple.pkpasses-data") \
	X(_UTTypeRemoteApplicationPlaceholder, "com.apple.remote-application-placeholder") \
	X(_UTTypeServersFolder, "com.apple.servers-folder") \
	X(_UTTypeSocket, "public.socket") \
	X(_UTTypeSpeaker, "public.speaker") \
	X(_UTTypeiMac, "com.apple.imac") \
	X(_UTTypeiOSDevice, "com.apple.ios-device") \
	X(_UTTypeiOSSimulator, "com.apple.ios-simulator") \
	X(_UTTypeiPad, "com.apple.ipad") \
	X(_UTTypeiPhone, "com.apple.iphone") \
	X(_UTTypeiPodTouch, "com.apple.ipod") \

static const char *const kUTConstantByIndex[] = {
	"public.item",
	"public.content",
	"public.composite-content",
	"public.disk-image",
	"public.data",
	"public.directory",
	"com.apple.resolvable",
	"public.symlink",
	"public.executable",
	"com.apple.mount-point",
	"com.apple.alias-file",
	"com.apple.bookmark",
	"public.url",
	"public.file-url",
	"public.text",
	"public.plain-text",
	"public.utf8-plain-text",
	"public.utf16-external-plain-text",
	"public.utf16-plain-text",
	"public.delimited-values-text",
	"public.comma-separated-values-text",
	"public.tab-separated-values-text",
	"public.utf8-tab-separated-values-text",
	"public.rtf",
	"public.html",
	"public.xml",
	"public.yaml",
	"public.css",
	"public.source-code",
	"public.assembly-source",
	"public.c-source",
	"public.objective-c-source",
	"public.swift-source",
	"public.c-plus-plus-source",
	"public.objective-c-plus-plus-source",
	"public.c-header",
	"public.c-plus-plus-header",
	"public.script",
	"com.apple.applescript.text",
	"com.apple.applescript.script",
	"com.apple.applescript.script-bundle",
	"com.netscape.javascript-source",
	"public.shell-script",
	"public.perl-script",
	"public.python-script",
	"public.ruby-script",
	"public.php-script",
	"public.make-source",
	"public.json",
	"com.apple.property-list",
	"com.apple.xml-property-list",
	"com.apple.binary-property-list",
	"com.adobe.pdf",
	"com.apple.rtfd",
	"com.apple.flat-rtfd",
	"com.apple.webarchive",
	"public.image",
	"public.jpeg",
	"public.tiff",
	"com.compuserve.gif",
	"public.png",
	"com.apple.icns",
	"com.microsoft.bmp",
	"com.microsoft.ico",
	"public.camera-raw-image",
	"public.svg-image",
	"com.apple.live-photo",
	"public.heif",
	"public.heic",
	"public.heics",
	"org.webmproject.webp",
	"com.ilm.openexr-image",
	"com.adobe.raw-image",
	"public.jpeg-xl",
	"public.3d-content",
	"com.pixar.universal-scene-description",
	"com.pixar.universal-scene-description-mobile",
	"com.apple.reality",
	"com.apple.scenekit.scene",
	"com.apple.arobject",
	"public.audiovisual-content",
	"public.movie",
	"public.video",
	"public.audio",
	"com.apple.quicktime-movie",
	"public.mpeg",
	"public.mpeg-2-video",
	"public.mpeg-2-transport-stream",
	"public.mp3",
	"public.mpeg-4",
	"public.mpeg-4-audio",
	"com.apple.protected-mpeg-4-audio",
	"com.apple.protected-mpeg-4-video",
	"public.avi",
	"public.aiff-audio",
	"com.microsoft.waveform-audio",
	"public.midi-audio",
	"public.playlist",
	"public.m3u-playlist",
	"public.folder",
	"public.volume",
	"com.apple.package",
	"com.apple.bundle",
	"com.apple.plugin",
	"com.apple.metadata-importer",
	"com.apple.quicklook-generator",
	"com.apple.xpc-service",
	"com.apple.framework",
	"com.apple.application",
	"com.apple.application-bundle",
	"com.apple.application-and-system-extension",
	"public.unix-executable",
	"com.microsoft.windows-executable",
	"com.apple.systempreference.prefpane",
	"public.archive",
	"org.gnu.gnu-zip-archive",
	"public.bzip2-archive",
	"public.zip-archive",
	"com.apple.archive",
	"public.tar-archive",
	"public.spreadsheet",
	"public.presentation",
	"public.database",
	"public.message",
	"public.contact",
	"public.vcard",
	"public.to-do-item",
	"public.calendar-event",
	"public.email-message",
	"com.apple.internet-location",
	"com.microsoft.internet-shortcut",
	"public.font",
	"public.bookmark",
	"com.rsa.pkcs-12",
	"public.x509-certificate",
	"org.idpf.epub-container",
	"public.log",
	"com.apple.haptics.ahap",
	"public.geojson",
	"com.apple.linkpresentation.metadata",
	"public.block-special",
	"public.character-special",
	"public.named-pipe",
	"public.socket",
	"public.device",
	"public.computer",
	"public.generic-pc",
	"public.speaker",
	"public.display",
	"com.apple.device",
	"com.apple.mac",
	"com.apple.imac",
	"com.apple.macpro",
	"com.apple.macmini",
	"com.apple.mac.laptop",
	"com.apple.macbook",
	"com.apple.macbookair",
	"com.apple.macbookpro",
	"com.apple.ios-device",
	"com.apple.ios-simulator",
	"com.apple.iphone",
	"com.apple.ipad",
	"com.apple.ipod",
	"com.apple.watch",
	"com.apple.apple-tv",
	"com.apple.homepod",
	"com.apple.visionpro",
	"com.apple.pkpass",
	"com.apple.pkpass-data",
	"com.apple.pkpasses-data",
	"public.heif-standard",
	"com.apple.encrypted-archive",
	"com.apple.mxi.file",
	"com.apple.remote-application-placeholder",
	"com.apple.drop-folder",
	"com.apple.applications-folder",
	"com.apple.library-folder",
	"com.apple.servers-folder",
	"com.apple.network-neighborhood",
	"com.apple.data-container",
	"public.app-category",
	"public.app-category.business",
	"public.app-category.developer-tools",
	"public.app-category.education",
	"public.app-category.entertainment",
	"public.app-category.finance",
	"public.app-category.games",
	"public.app-category.action-games",
	"public.app-category.adventure-games",
	"public.app-category.arcade-games",
	"public.app-category.board-games",
	"public.app-category.card-games",
	"public.app-category.casino-games",
	"public.app-category.dice-games",
	"public.app-category.educational-games",
	"public.app-category.family-games",
	"public.app-category.kids-games",
	"public.app-category.music-games",
	"public.app-category.puzzle-games",
	"public.app-category.racing-games",
	"public.app-category.role-playing-games",
	"public.app-category.simulation-games",
	"public.app-category.sports-games",
	"public.app-category.strategy-games",
	"public.app-category.trivia-games",
	"public.app-category.word-games",
	"public.app-category.graphics-design",
	"public.app-category.healthcare-fitness",
	"public.app-category.lifestyle",
	"public.app-category.medical",
	"public.app-category.music",
	"public.app-category.news",
	"public.app-category.photography",
	"public.app-category.productivity",
	"public.app-category.reference",
	"public.app-category.social-networking",
	"public.app-category.sports",
	"public.app-category.travel",
	"public.app-category.utilities",
	"public.app-category.video",
	"public.app-category.weather",
	"public.app-category.bookmarks",
	"public.app-category.books",
	"public.app-category.navigation",
	"public.app-category.photography-and-video",
	"public.app-category.food-and-drink",
	"public.app-category.shopping",
	"public.app-category.magazines-and-newspapers",
};
