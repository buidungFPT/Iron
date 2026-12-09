"""Run inside Unreal Editor Python. Imports generated WAV assets and assigns routing."""
import json, os
import unreal
ROOT='/Game/CombatFX/Audio'; SRC=os.path.abspath(os.path.join(os.path.dirname(__file__),'Generated','Audio'))

def asset(path): return unreal.load_asset(path)
def factory():
    f=unreal.SoundFactory(); f.set_editor_property('create_new_asset',True); return f

def main():
    tools=unreal.AssetToolsHelpers.get_asset_tools(); imported=[]
    for fn in sorted(os.listdir(SRC)):
        if not fn.endswith('.wav'): continue
        name=fn[:-4]; task=unreal.AssetImportTask(); task.filename=os.path.join(SRC,fn); task.destination_path=ROOT; task.destination_name=name; task.replace_existing=True; task.automated=True; task.factory=factory(); tools.import_asset_tasks([task]); imported.append(ROOT+'/'+name)
    att=unreal.SoundAttenuationFactory().factory_create_new('ATT_Combat',unreal.get_transient_package(),unreal.SoundAttenuation,unreal.get_default_object(unreal.SoundAttenuationFactory()))
    att.attenuation.b_attenuate=True; att.attenuation.b_spatialize=True; att.attenuation.falloff_distance=5700.0; att.attenuation.distance_algorithm=unreal.AttenuationDistanceModel.LINEAR
    large=unreal.SoundAttenuationFactory().factory_create_new('ATT_CombatLarge',unreal.get_transient_package(),unreal.SoundAttenuation,unreal.get_default_object(unreal.SoundAttenuationFactory()))
    large.attenuation.b_attenuate=True; large.attenuation.b_spatialize=True; large.attenuation.falloff_distance=6000.0
    con_shot=unreal.SoundConcurrency(name='SC_CombatShot'); con_shot.max_count=6; con_shot.retrigger_time=0.0; con_shot.resolve_rule=unreal.SoundConcurrencyResolveRule.STOP_FARTHEST_THEN_OLDEST
    con_imp=unreal.SoundConcurrency(name='SC_CombatImpact'); con_imp.max_count=8
    large_names={'SFX_Explosion_Small','SFX_Explosion_Large','SFX_Death_Robot','SFX_Fire_Artillery'}
    for path in imported:
        sw=asset(path); n=path.rsplit('/',1)[-1]
        if not sw: continue
        if n.endswith('_Loop'): sw.looping=True
        sw.attenuation_settings=large if n in large_names else att
        sw.sound_concurrency_settings=con_imp if ('Impact' in n or 'Explosion' in n or 'Death' in n) else con_shot
        unreal.EditorAssetLibrary.save_loaded_asset(sw)
    meta={'root':ROOT,'assets':imported,'attenuation':{'ATT_Combat':'200-5700cm spatialized','ATT_CombatLarge':'200-6000cm spatialized'},'concurrency':{'SC_CombatShot':{'max_count':6,'rule':'StopFarthestThenOldest'},'SC_CombatImpact':{'max_count':8}}}
    out=os.path.abspath(os.path.join(os.path.dirname(__file__),'..','..','docs','work','combat-fx-assets','lane-9','audio-import.json'))
    with open(out,'w',encoding='utf-8') as f: json.dump(meta,f,indent=2)
    print('FX_AUDIO_OK',len(imported))
if __name__=='__main__': main()
