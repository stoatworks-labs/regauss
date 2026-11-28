#pragma once

#include <FFGLSDK.h>

#include <chrono>

#include "Controls.h"
#include "PassBuffer.h"
#include "Presets.h"
#include "StoatworksAboutParams.h"

/**
    (re)gauss -- a magnet near a television, and the coil that fixes it.

    A colour CRT paints its picture by steering three electron beams with a
    magnetic field. Put another magnetic field anywhere near it and the beams
    go somewhere else. That is the entire plugin: one vector field over the
    tube's face, read three times -- once per gun -- and the three things
    everybody recognises fall out of it rather than being drawn.

      * the picture leans and bulges                     (geometry error)
      * every edge grows coloured fringes                (convergence error,
                                                          from the field's
                                                          GRADIENT, not its
                                                          strength)
      * whole regions turn the wrong colour              (purity error, from
                                                          the field measured in
                                                          shadow-mask pitches)

    The Degauss button is not an animation over the top of that. It fires a
    decaying alternating field, and the mask's own magnetisation is walked down
    by the same envelope -- so pressing it genuinely clears the state the
    plugin has accumulated, the picture swells and dims while the coil loads
    the HT, and then the set is clean until it magnetises again.

    See Field.h for the model, Shaders.h for the passes, and AGENTS.md for the
    traps.
*/
class Regauss : public CFFGLPlugin
{
public:
	/// Clock test hook. The offline harness DECLARES its unit rather than
	/// leaving the calibration to infer one -- an absolute time handed over in
	/// a single frame is genuinely ambiguous, and an implicit unit is what let
	/// the millisecond bug through in the first place.
	void SetClockScaleForTest( double scale );

	/// Preset test hooks for `rgtest --hosts`: the ParamIDs a preset drives,
	/// in presets::Param order, and the id of the Preset choice itself.
	static const unsigned int* PresetParamIDsForTest( int& count );
	static unsigned int PresetIDForTest();

	Regauss();

	//CFFGLPlugin
	FFResult InitGL( const FFGLViewportStruct* vp ) override;
	FFResult ProcessOpenGL( ProcessOpenGLStruct* pGL ) override;
	FFResult DeInitGL() override;

	FFResult SetFloatParameter( unsigned int index, float value ) override;
	float GetFloatParameter( unsigned int index ) override;

	char* GetTextParameter( unsigned int index ) override;

	/// Display-only text still has to accept a write.
	///
	/// `instantiateGL` sets EVERY parameter's default on a fresh instance and
	/// deletes the instance if any set returns FF_FAIL (SDK b1afaf9, FFGL.cpp
	/// ~289), and the base class's SetTextParameter is a stub that returns
	/// FF_FAIL. So a plugin that declares the About text block without
	/// overriding this cannot be instantiated by any real host at all -- while
	/// remaining perfectly happy in every harness in this repo, because they
	/// drive the plugin class directly and never go through plugMain.
	FFResult SetTextParameter( unsigned int index, const char* value ) override;

	FFResult SetTime( double time ) override;

private:
	/// Everything the operator can reach, in the order Resolume shows them:
	/// what is in the room, what the beam does about it, the coil, the tube,
	/// and where you are sitting.
	enum ParamID : FFUInt32
	{
		//Mode
		PT_MODE,

		//Field
		PT_LAYOUT,
		PT_MAGNETISATION,
		PT_SEED,
		PT_WANDER,
		PT_INTERFERENCE,
		PT_FREQUENCY,

		//Beam
		PT_DEFLECTION,
		PT_PURITY,
		PT_CONVERGENCE,
		PT_OVERSCAN,

		//Degauss
		PT_DEGAUSS,
		PT_AUTO,
		PT_INTERVAL,
		PT_DURATION,
		PT_INTENSITY,
		PT_COIL_SAG,
		PT_RECOVERY,

		//Tube
		PT_MASK_PATTERN,
		PT_MASK_PITCH,
		PT_MASK_STRENGTH,
		PT_SCANLINES,
		PT_LINE_COUNT,
		PT_BEAM_BLOOM,
		PT_PERSISTENCE,
		PT_HALATION,
		PT_BRIGHTNESS,
		PT_CONTRAST,

		//Geometry
		PT_CURVATURE,
		PT_CORNER_RADIUS,
		PT_PERSPECTIVE_X,
		PT_PERSPECTIVE_Y,
		PT_ZOOM,
		PT_VIGNETTE,

		//Audio. FFGL only -- OFX hosts deliver no spectrum, so the OpenFX
		//build simply never fills these in and the term falls out of drive().
		PT_AUDIO_FFT,
		PT_AUDIO_DRIVE,
		PT_AUDIO_BAND,
		PT_AUDIO_RELEASE,
		PT_AUDIO_TRIGGER,
		PT_AUDIO_THRESHOLD,

		//Preset. Declared after the real controls so their IDs -- which a
		//saved composition refers to -- do not shift under existing users.
		PT_PRESET,

		//About. FFGL has no window, so the name, the version and the links are
		//parameters the host draws. See StoatworksAboutParams.h.
		PT_ABOUT_FIRST,
		PT_COUNT = PT_ABOUT_FIRST + stoatworks::about::kParamCount
	};

	/// The ParamID each presets::Param drives, in presets::Param order. The
	/// preset table stays host-agnostic; this is the FFGL binding of it.
	static constexpr unsigned int kPresetParamIDs[ regauss::presets::kParamCount ] = {
		PT_MODE, PT_LAYOUT, PT_MAGNETISATION, PT_WANDER, PT_INTERFERENCE, PT_FREQUENCY,
		PT_DEFLECTION, PT_PURITY, PT_CONVERGENCE, PT_OVERSCAN,
		PT_AUTO, PT_INTERVAL, PT_DURATION, PT_INTENSITY, PT_COIL_SAG, PT_RECOVERY,
		PT_MASK_PATTERN, PT_MASK_PITCH, PT_MASK_STRENGTH, PT_SCANLINES, PT_LINE_COUNT,
		PT_BEAM_BLOOM, PT_PERSISTENCE, PT_HALATION, PT_BRIGHTNESS, PT_CONTRAST,
		PT_CURVATURE, PT_CORNER_RADIUS, PT_VIGNETTE
	};

	void applyPreset( int presetIndex );

	/// What a preset sets `id` to, or -1 when the preset does not cover it.
	float presetValue( int presetIndex, unsigned int id ) const;

	/// True when the host is handing back a value it already holds -- either
	/// the active preset's own value echoed back, or the value it sent before
	/// the preset, still being pushed because it ignores value events. Neither
	/// is the operator moving a slider (vertigo issue #2).
	bool hostIsRestatingItself( unsigned int index, float value );
	void seedHostSaid();

	/// Read the host's spectrum and fold it down to one number.
	///
	/// **This is the speaker's own field.** The plugin's default layout is an
	/// unshielded speaker beside the set, and a speaker's stray field is not
	/// *like* the audio signal -- it IS the audio signal, because the voice
	/// coil current is the music and the magnet assembly leaks it. So the
	/// audio does not drive a new effect here; it drives the field that was
	/// already there, and everything downstream of the field follows on its
	/// own. Which is also why Band is worded as which driver in the cabinet:
	/// a woofer leaks the bass, a tweeter the treble.
	void updateAudio( double now );

	/// Number of FFT bins the host is asked for. The fleet's figure, and what
	/// Resolume delivers.
	static constexpr int kAudioBins = 64;

	bool compileShaders();
	void releaseBuffers();

	/// The host's clock, in seconds, whatever unit it arrived in.
	///
	/// Resolume sends `SetTime` in MILLISECONDS -- measured live in Arena
	/// 7.27.1 at 20.0 per frame at 50 fps. The FFGL header never says, this
	/// repo's own harness sends seconds, and the SDK's Particles sample
	/// quietly divides by a thousand. Getting it wrong here is not a subtle
	/// mis-tuning: a one-second degauss would last a millisecond and the beat
	/// grid would be off by three orders of magnitude. So the unit is decided
	/// from the first plausible frame delta and nothing consumes `hostTime`
	/// raw.
	double nowSeconds();

	/// When the coil last fired, in the same seconds, or negative for "not
	/// yet". The later of the manual button and whatever the Auto schedule
	/// says.
	float lastTrigger( double now ) const;

	ffglex::FFGLShader beamShader;
	ffglex::FFGLShader phosphorShader;
	ffglex::FFGLShader bloomShader;
	ffglex::FFGLShader blurShader;
	ffglex::FFGLShader screenShader;
	ffglex::FFGLScreenQuad quad;

	regauss::PassBuffer beamBuffer;
	regauss::PassBuffer phosphorBuffer[ 2 ];
	regauss::PassBuffer bloomBuffer[ 3 ];

	int phosphorIndex = 0;//!< which half of the ping-pong this frame writes to

	//--- the clock ---------------------------------------------------------
	bool hostTimeSeen = false;
	std::chrono::steady_clock::time_point startTime;
	double clockScale  = 0.0; //!< 0 = undecided, 1 = seconds, 0.001 = milliseconds
	double lastWallTime = -1.0;
	int secondsVotes    = 0;
	int millisVotes     = 0;
	double lastRawTime = -1.0;
	double lastNow     = -1.0;
	int clockFrames    = 0;

	/// How long the beam takes to paint one raster, measured from the host's
	/// own frame delta rather than assumed.
	///
	/// It has to be real, because it is what decides whether mains
	/// interference stands still or rolls: a 50 Hz field on a set scanning at
	/// 50 Hz puts every line at the same phase and the bend does not move,
	/// and one hertz out it crawls. Assume 60 and that behaviour is simply
	/// wrong at any other rate.
	double scanPeriod = 1.0 / 60.0;

	/// Set by the Degauss button, on the rising edge only.
	double manualTrigger = -1.0;

	//--- audio -------------------------------------------------------------
	/// Per-bin smoothed magnitudes: instant attack, exponential release.
	float audioBins[ kAudioBins ] = {};
	/// The band-selected level the field is actually driven by.
	float audioLevel = 0.0f;
	/// Previous frame's level, for the rising-edge test on the coil trigger.
	float audioPrevious = 0.0f;
	double audioClock = -1.0;
	double lastAudioTrigger = -1.0;

	/// Zero-initialised: the constructor writes a default for every real
	/// control, but the About block's ids are never stored to -- pressing a
	/// button opens a browser and returns -- so without this GetFloatParameter
	/// hands the host whatever was on the stack for them.
	float params[ PT_COUNT ] = {};

	/// The last value the HOST sent for each control, which is not always what
	/// params[] holds: applyPreset writes params[] and the host has not said
	/// anything. Seeded from params[] on the first parameter call.
	float hostSaid[ PT_COUNT ] = {};
	bool hostSaidSeeded = false;

	/// GetTextParameter hands the host a bare pointer, so the string has to
	/// outlive the call.
	std::string aboutText;
};
