/* <AVFoundation/AVFoundation.h> for the Mach-O build: HAND-WRITTEN declarations of the public AVFoundation API that the applications of the apps repository use (Magnifier, Photo Booth,
 * QuickTime Player, Voice Memos), from the documented API; Apple's header is not open.  The implementation is the Mac's AVFoundation that dyld loads at run time, so every signature must be the
 * documented one.  Cross-check: apps/common/tools/compare-macho.py. */
#import <Cocoa/Cocoa.h>
#import <CoreMedia/CoreMedia.h>
#import <CoreImage/CoreImage.h>
#import <CoreAudio/CoreAudio.h>

typedef NSString *AVMediaType;
typedef NSString *AVFileType;
typedef NSString *AVLayerVideoGravity;
typedef NSString *AVAssetExportPreset;
typedef NSString *AVCaptureDeviceType;
extern AVMediaType const AVMediaTypeVideo, AVMediaTypeAudio, AVMediaTypeMuxed;
extern AVFileType const AVFileTypeQuickTimeMovie, AVFileTypeAppleM4A, AVFileTypeMPEG4;
extern AVLayerVideoGravity const AVLayerVideoGravityResizeAspect, AVLayerVideoGravityResizeAspectFill, AVLayerVideoGravityResize;
extern NSString *const AVAssetExportPresetPassthrough, *const AVAssetExportPresetAppleM4A, *const AVAssetExportPreset640x480, *const AVAssetExportPreset1280x720, *const AVAssetExportPreset1920x1080, *const AVAssetExportPreset3840x2160;
extern NSString *const AVFormatIDKey, *const AVSampleRateKey, *const AVNumberOfChannelsKey, *const AVEncoderAudioQualityKey, *const AVEncoderBitRateKey, *const AVLinearPCMBitDepthKey;
extern AVCaptureDeviceType const AVCaptureDeviceTypeBuiltInWideAngleCamera, AVCaptureDeviceTypeExternal, AVCaptureDeviceTypeContinuityCamera, AVCaptureDeviceTypeDeskViewCamera;
typedef NS_ENUM(NSInteger, AVCaptureDevicePosition) { AVCaptureDevicePositionUnspecified = 0, AVCaptureDevicePositionBack = 1, AVCaptureDevicePositionFront = 2 };
typedef NS_ENUM(NSInteger, AVAssetExportSessionStatus) { AVAssetExportSessionStatusUnknown = 0, AVAssetExportSessionStatusWaiting = 1, AVAssetExportSessionStatusExporting = 2, AVAssetExportSessionStatusCompleted = 3,
	AVAssetExportSessionStatusFailed = 4, AVAssetExportSessionStatusCancelled = 5 };
typedef uint32_t AVAudioFrameCount;
typedef int64_t AVAudioFramePosition;
@class AVAudioPlayer, AVAudioRecorder, AVAudioFormat, AVCaptureOutput, AVCaptureConnection, AVAssetTrack, AVPlayerItem, AVCaptureInput;
typedef struct opaqueCMSampleBuffer *CMSampleBufferRef;

typedef NS_ENUM(NSInteger, AVAuthorizationStatus) { AVAuthorizationStatusNotDetermined = 0, AVAuthorizationStatusRestricted = 1, AVAuthorizationStatusDenied = 2, AVAuthorizationStatusAuthorized = 3 };
@protocol AVAsynchronousKeyValueLoading
- (void)loadValuesAsynchronouslyForKeys:(NSArray<NSString *> *)keys completionHandler:(void (^)(void))handler;
@end
@interface AVAsset : NSObject <NSCopying, AVAsynchronousKeyValueLoading>
+ (instancetype)assetWithURL:(NSURL *)URL;
@property (readonly) CMTime duration;
@property (readonly) BOOL playable;
@property (readonly, copy) NSArray<AVAssetTrack *> *tracks;
- (NSArray<AVAssetTrack *> *)tracksWithMediaType:(AVMediaType)mediaType;
@end
@interface AVURLAsset : AVAsset
+ (instancetype)URLAssetWithURL:(NSURL *)URL options:(NSDictionary<NSString *, id> *)options;
- (instancetype)initWithURL:(NSURL *)URL options:(NSDictionary<NSString *, id> *)options;
@property (readonly, copy) NSURL *URL;
@end
@interface AVAssetTrack : NSObject <NSCopying>
@property (readonly) CGAffineTransform preferredTransform;
@property (readonly) CMTimeRange timeRange;
@property (readonly, copy) AVMediaType mediaType;
@property (readonly) CGSize naturalSize;
@property (readonly) float nominalFrameRate;
@end
@interface AVAssetExportSession : NSObject
+ (instancetype)exportSessionWithAsset:(AVAsset *)asset presetName:(NSString *)presetName;
@property (copy) NSURL *outputURL;
@property (copy) AVFileType outputFileType;
@property (readonly) AVAssetExportSessionStatus status;
@property (readonly, copy) NSError *error;
@property (readonly) float progress;
@property CMTimeRange timeRange;
- (void)exportAsynchronouslyWithCompletionHandler:(void (^)(void))handler;
- (void)cancelExport;
@end

@interface AVPlayerItem : NSObject <NSCopying>
+ (instancetype)playerItemWithURL:(NSURL *)URL;
+ (instancetype)playerItemWithAsset:(AVAsset *)asset;
@property (readonly) AVAsset *asset;
@property (readonly) CMTime duration;
@property (readonly) NSError *error;
@property CMTime forwardPlaybackEndTime;
@property CMTime reversePlaybackEndTime;
@end
@interface AVPlayer : NSObject
+ (instancetype)playerWithURL:(NSURL *)URL;
+ (instancetype)playerWithPlayerItem:(AVPlayerItem *)item;
- (instancetype)initWithURL:(NSURL *)URL;
- (instancetype)initWithPlayerItem:(AVPlayerItem *)item;
@property (readonly) AVPlayerItem *currentItem;
@property float rate;
@property float volume;
@property (getter=isMuted) BOOL muted;
- (void)play;
- (void)pause;
- (CMTime)currentTime;
- (void)seekToTime:(CMTime)time;
- (void)replaceCurrentItemWithPlayerItem:(AVPlayerItem *)item;
- (id)addPeriodicTimeObserverForInterval:(CMTime)interval queue:(dispatch_queue_t)queue usingBlock:(void (^)(CMTime time))block;
- (void)removeTimeObserver:(id)observer;
@end

@protocol AVAudioPlayerDelegate <NSObject>
@optional
- (void)audioPlayerDidFinishPlaying:(AVAudioPlayer *)player successfully:(BOOL)flag;
- (void)audioPlayerDecodeErrorDidOccur:(AVAudioPlayer *)player error:(NSError *)error;
@end
@protocol AVAudioRecorderDelegate <NSObject>
@optional
- (void)audioRecorderDidFinishRecording:(AVAudioRecorder *)recorder successfully:(BOOL)flag;
- (void)audioRecorderEncodeErrorDidOccur:(AVAudioRecorder *)recorder error:(NSError *)error;
@end
@interface AVAudioPlayer : NSObject
- (instancetype)initWithContentsOfURL:(NSURL *)url error:(NSError **)outError;
- (instancetype)initWithData:(NSData *)data error:(NSError **)outError;
@property (assign) id<AVAudioPlayerDelegate> delegate;
@property (readonly, getter=isPlaying) BOOL playing;
@property (readonly) NSTimeInterval duration;
@property NSTimeInterval currentTime;
@property float volume;
@property float rate;
@property BOOL enableRate;
@property NSInteger numberOfLoops;
- (BOOL)prepareToPlay;
- (BOOL)play;
- (void)pause;
- (void)stop;
@end
@interface AVAudioRecorder : NSObject
- (instancetype)initWithURL:(NSURL *)url settings:(NSDictionary<NSString *, id> *)settings error:(NSError **)outError;
@property (assign) id<AVAudioRecorderDelegate> delegate;
@property (readonly, getter=isRecording) BOOL recording;
@property (readonly) NSTimeInterval currentTime;
@property (getter=isMeteringEnabled) BOOL meteringEnabled;
@property (readonly, copy) NSURL *url;
- (BOOL)prepareToRecord;
- (BOOL)record;
- (void)pause;
- (void)stop;
- (BOOL)deleteRecording;
- (void)updateMeters;
- (float)averagePowerForChannel:(NSUInteger)channelNumber;
- (float)peakPowerForChannel:(NSUInteger)channelNumber;
@end
@interface AVAudioFormat : NSObject <NSSecureCoding>
@property (readonly) double sampleRate;
@property (readonly) uint32_t channelCount;
@end
@interface AVAudioPCMBuffer : NSObject
- (instancetype)initWithPCMFormat:(AVAudioFormat *)format frameCapacity:(AVAudioFrameCount)frameCapacity;
@property (readonly) AVAudioFrameCount frameCapacity;
@property AVAudioFrameCount frameLength;
@property (readonly) float *const *floatChannelData;
@property (readonly) AVAudioFormat *format;
@end
@interface AVAudioFile : NSObject
- (instancetype)initForReading:(NSURL *)fileURL error:(NSError **)outError;
@property (readonly) AVAudioFramePosition length;
@property (readonly) AVAudioFormat *processingFormat;
@property AVAudioFramePosition framePosition;
- (BOOL)readIntoBuffer:(AVAudioPCMBuffer *)buffer error:(NSError **)outError;
- (BOOL)readIntoBuffer:(AVAudioPCMBuffer *)buffer frameCount:(AVAudioFrameCount)frames error:(NSError **)outError;
@end

@interface AVCaptureDevice : NSObject
+ (void)requestAccessForMediaType:(AVMediaType)mediaType completionHandler:(void (^)(BOOL granted))handler;
+ (AVAuthorizationStatus)authorizationStatusForMediaType:(AVMediaType)mediaType;
+ (NSArray<AVCaptureDevice *> *)devicesWithMediaType:(AVMediaType)mediaType;
+ (AVCaptureDevice *)defaultDeviceWithMediaType:(AVMediaType)mediaType;
@property (readonly, copy) NSString *uniqueID;
@property (readonly, copy) NSString *localizedName;
@property (readonly, copy) NSString *modelID;
@property (readonly) AVCaptureDevicePosition position;
@end
@interface AVCaptureDeviceDiscoverySession : NSObject
+ (instancetype)discoverySessionWithDeviceTypes:(NSArray<AVCaptureDeviceType> *)deviceTypes mediaType:(AVMediaType)mediaType position:(AVCaptureDevicePosition)position;
@property (readonly) NSArray<AVCaptureDevice *> *devices;
@end
@interface AVCaptureInput : NSObject
@end
@interface AVCaptureDeviceInput : AVCaptureInput
+ (instancetype)deviceInputWithDevice:(AVCaptureDevice *)device error:(NSError **)outError;
@property (readonly) AVCaptureDevice *device;
@end
@interface AVCaptureOutput : NSObject
@end
@protocol AVCaptureVideoDataOutputSampleBufferDelegate <NSObject>
@optional
- (void)captureOutput:(AVCaptureOutput *)output didOutputSampleBuffer:(CMSampleBufferRef)sampleBuffer fromConnection:(AVCaptureConnection *)connection;
@end
@interface AVCaptureVideoDataOutput : AVCaptureOutput
@property BOOL alwaysDiscardsLateVideoFrames;
@property (copy) NSDictionary<NSString *, id> *videoSettings;
- (void)setSampleBufferDelegate:(id<AVCaptureVideoDataOutputSampleBufferDelegate>)sampleBufferDelegate queue:(dispatch_queue_t)sampleBufferCallbackQueue;
@end
@interface AVCaptureConnection : NSObject
@property (getter=isEnabled) BOOL enabled;
@property (getter=isVideoMirrored) BOOL videoMirrored;
@property BOOL automaticallyAdjustsVideoMirroring;
@end
@interface AVCaptureSession : NSObject
@property (copy) NSString *sessionPreset;
@property (readonly, getter=isRunning) BOOL running;
- (BOOL)canAddInput:(AVCaptureInput *)input;
- (void)addInput:(AVCaptureInput *)input;
- (void)removeInput:(AVCaptureInput *)input;
- (BOOL)canAddOutput:(AVCaptureOutput *)output;
- (void)addOutput:(AVCaptureOutput *)output;
- (void)beginConfiguration;
- (void)commitConfiguration;
- (void)startRunning;
- (void)stopRunning;
@end
@interface AVCaptureVideoPreviewLayer : CALayer
+ (instancetype)layerWithSession:(AVCaptureSession *)session;
- (instancetype)initWithSession:(AVCaptureSession *)session;
@property (copy) AVLayerVideoGravity videoGravity;
@property (readonly) AVCaptureConnection *connection;
@property (strong) AVCaptureSession *session;
@end
