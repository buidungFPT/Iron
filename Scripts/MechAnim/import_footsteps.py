"""Run inside Unreal Editor Python. Writes metadata only after a successful import."""
import json
import os
import unreal

ROOT = '/Game/MechAnim/Audio'
SRC = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'Generated', 'Audio')


def asset(tools, name, cls, factory):
    obj = unreal.load_asset(ROOT + '/' + name)
    if obj is None:
        obj = tools.create_asset(name, ROOT, cls, factory)
    if not isinstance(obj, cls):
        raise RuntimeError('Missing or wrong asset type: ' + ROOT + '/' + name)
    return obj


def save(obj):
    if not unreal.EditorAssetLibrary.save_loaded_asset(obj, only_if_is_dirty=False):
        raise RuntimeError('Failed to save ' + obj.get_path_name())


def attenuation(tools, name, outer_cm):
    obj = asset(tools, name, unreal.SoundAttenuation, unreal.SoundAttenuationFactory())
    settings = obj.get_editor_property('attenuation')
    settings.set_editor_property('spatialize', True)
    settings.set_editor_property('attenuate', True)
    settings.set_editor_property('attenuation_shape', unreal.AttenuationShape.SPHERE)
    settings.set_editor_property('attenuation_shape_extents', unreal.Vector(200.0, 0.0, 0.0))
    settings.set_editor_property('falloff_distance', outer_cm - 200.0)
    settings.set_editor_property('distance_algorithm', unreal.AttenuationDistanceModel.LINEAR)
    obj.set_editor_property('attenuation', settings)
    save(obj)
    return obj


def main():
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    expected = {f'SFX_Step_{group}_{i:02d}' for group in ('Light', 'Medium', 'Heavy', 'Titan') for i in range(1, 4)}
    expected.update(('SFX_Servo_Loop', 'SFX_Servo_Stop', 'SFX_Land_Heavy', 'SFX_Collapse'))
    if {fn[:-4] for fn in os.listdir(SRC) if fn.endswith('.wav')} != expected:
        raise RuntimeError('Expected exactly the 16 MechAnim WAV files')
    att = attenuation(tools, 'ATT_Footstep', 4000.0)
    titan = attenuation(tools, 'ATT_FootstepTitan', 6000.0)
    con = asset(tools, 'SC_Footstep', unreal.SoundConcurrency, unreal.SoundConcurrencyFactory())
    settings = con.get_editor_property('concurrency')
    settings.set_editor_property('max_count', 8)
    settings.set_editor_property('resolution_rule', unreal.MaxConcurrentResolutionRule.STOP_FARTHEST_THEN_OLDEST)
    con.set_editor_property('concurrency', settings)
    save(con)
    imported = []
    groups = {name: [] for name in ('Light', 'Medium', 'Heavy', 'Titan', 'Servo', 'Events')}
    for name in sorted(expected):
        task = unreal.AssetImportTask()
        task.set_editor_property('filename', os.path.join(SRC, name + '.wav'))
        task.set_editor_property('destination_path', ROOT)
        task.set_editor_property('destination_name', name)
        task.set_editor_property('replace_existing', True)
        task.set_editor_property('automated', True)
        tools.import_asset_tasks([task])
        path = ROOT + '/' + name
        if path not in [p.split('.')[0] for p in task.get_editor_property('imported_object_paths')]:
            raise RuntimeError('Import failed: ' + path)
        sound = unreal.load_asset(path)
        if not isinstance(sound, unreal.SoundWave):
            raise RuntimeError('Missing SoundWave: ' + path)
        sound.set_editor_property('looping', name.endswith('_Loop'))
        sound.set_editor_property('attenuation_settings', titan if ('Titan' in name or name == 'SFX_Land_Heavy') else att)
        sound.set_editor_property('override_concurrency', False)
        sound.set_editor_property('concurrency_set', {con})
        save(sound)
        imported.append(path)
        group = name.split('_')[2] if name.startswith('SFX_Step_') else ('Servo' if name.startswith('SFX_Servo_') else 'Events')
        groups[group].append(path)
    meta = {
        'root': ROOT, 'assets': imported, 'groups': groups,
        'attenuation': {
            'ATT_Footstep': {'inner_radius_cm': 200, 'falloff_distance_cm': 3800, 'outer_radius_cm': 4000},
            'ATT_FootstepTitan': {'inner_radius_cm': 200, 'falloff_distance_cm': 5800, 'outer_radius_cm': 6000}},
        'concurrency': {'SC_Footstep': {'max_count': 8, 'rule': 'StopFarthestThenOldest'}}}
    out = os.path.join(os.path.dirname(SRC), '..', '..', '..', 'docs', 'work', 'mech-animation', 'footsteps-import.json')
    with open(os.path.abspath(out), 'w', encoding='utf-8') as handle:
        json.dump(meta, handle, indent=2)
        handle.write('\n')
    print('STEP_AUDIO_OK', len(imported))


if __name__ == '__main__':
    main()
