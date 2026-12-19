/* <Automator/Automator.h> for the Mach-O build: HAND-WRITTEN declarations of the public Automator (AMWorkflow, AMBundleAction, AMWorkflowController, AMWorkflowView) API that the applications of the apps repository use, written from the documented API (Apple's header is not
 * open).  The implementation is the Mac's framework that dyld loads at run time; every signature here must be the documented one.  Only what an application uses is declared. */
#import <Cocoa/Cocoa.h>
@class AMAction, AMWorkflow, AMWorkflowController, AMWorkflowView;
@interface AMAction : NSObject
@property (readonly, copy) NSString *name;
@end
@interface AMBundleAction : AMAction
- (instancetype)initWithContentsOfURL:(NSURL *)fileURL error:(NSError **)outError;
@property (readonly, strong) NSView *view;
@end
@interface AMWorkflow : NSObject
- (instancetype)initWithContentsOfURL:(NSURL *)fileURL error:(NSError **)outError;
- (BOOL)writeToURL:(NSURL *)fileURL error:(NSError **)outError;
@property (readonly, copy) NSArray<AMAction *> *actions;
- (void)addAction:(AMAction *)action;
- (void)insertAction:(AMAction *)action atIndex:(NSUInteger)index;
- (void)removeAction:(AMAction *)action;
@end
@protocol AMWorkflowControllerDelegate <NSObject>
@optional
- (void)workflowController:(AMWorkflowController *)controller willRunAction:(AMAction *)action;
- (void)workflowController:(AMWorkflowController *)controller didRunAction:(AMAction *)action;
- (void)workflowController:(AMWorkflowController *)controller didError:(NSError *)error;
- (void)workflowControllerWillRun:(AMWorkflowController *)controller;
- (void)workflowControllerDidRun:(AMWorkflowController *)controller;
- (void)workflowControllerDidStop:(AMWorkflowController *)controller;
@end
@interface AMWorkflowController : NSObject
@property (strong) AMWorkflow *workflow;
@property (strong) AMWorkflowView *workflowView;
@property (assign) id<AMWorkflowControllerDelegate> delegate;
@property (readonly, getter=isRunning) BOOL running;
- (void)run:(id)sender;
- (void)stop:(id)sender;
- (void)step:(id)sender;
@end
@interface AMWorkflowView : NSView
@property (strong) AMWorkflowController *workflowController;
@property (getter=isEditable) BOOL editable;
@end

@interface AMWorkflow (PearAutomatorRun)
+ (id)runWorkflowAtURL:(NSURL *)fileURL withInput:(id)input error:(NSError **)error;
@end
