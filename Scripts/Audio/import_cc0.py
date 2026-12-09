"""Run with Unreal's PythonScript commandlet; import selected downloaded CC0 SFX."""
import json
from pathlib import Path
import unreal as u

ROOT = Path(u.Paths.project_dir()).resolve()
SOURCE = ROOT / 'Assets/Audio/CC0/Unreal_WAV'
DEST = '/Game/Audio/CC0'
SAMPLES = {
    'S_Gunfire': '01_Gunfire/25_cc0_bang_firework_sfx__shot_03.wav',
    'S_Cannon': '03_Cannon/25_cc0_bang_firework_sfx__cannon_03.wav',
    'S_Rocket': '02_Missile_Explosions/25_cc0_bang_firework_sfx__fw_01.wav',
    'S_Energy': '05_Energy_Cannon/sci_fi_sounds__laserLarge_000.wav',
    'S_Impact': '06_Mechanical/sci_fi_sounds__impactMetal_002.wav',
    'S_Explosion': '02_Missile_Explosions/mechanical_explosion__mechanical_explosion.wav',
    'S_Death': '02_Missile_Explosions/sci_fi_sounds__explosionCrunch_004.wav',
    'S_Step': '04_Movement/mech_stomp_step_sound__stomp.wav',
    'S_Mechanical': '06_Mechanical/mechanical_sounds__mechanical2.wav',
}

tools = u.AssetToolsHelpers.get_asset_tools()
report = []
for name, relative in SAMPLES.items():
    source = SOURCE / relative
    assert source.is_file(), source
    task = u.AssetImportTask()
    task.filename = str(source)
    task.destination_path = DEST
    task.destination_name = name
    task.replace_existing = True
    task.automated = True
    task.factory = u.SoundFactory()
    tools.import_asset_tasks([task])
    wave = u.load_asset(DEST + '/' + name)
    assert isinstance(wave, u.SoundWave), name
    wave.set_editor_property('looping', False)
    u.EditorAssetLibrary.save_loaded_asset(wave)
    report.append({'asset': wave.get_path_name(), 'source': str(source), 'license': 'CC0-1.0'})
(ROOT / 'docs/work/cc0-audio-integration/import-report.json').write_text(json.dumps(report, indent=2))
print('CC0_AUDIO_IMPORT_OK', len(report))
