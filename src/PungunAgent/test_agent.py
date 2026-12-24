"""Integration check. Writes only to a temporary copy and the editor backup directory."""
import base64, json, subprocess, tempfile, shutil, sys
from pathlib import Path

exe, game, sample = [Path(arg).resolve() for arg in sys.argv[1:]]
mod = game / "scripts/mods/s8.pungun"

def run(*cmd, data={}, fail=False):
    result = subprocess.run([exe,*cmd,"-"],input=json.dumps(data).encode(),capture_output=True,timeout=45)
    assert bool(result.returncode)==fail, (result.stderr[:500], result.stdout[:200])
    return json.loads(result.stderr if fail else result.stdout)

def session(options, test):
    with subprocess.Popen([exe,*options,"mcp"],stdin=subprocess.PIPE,stdout=subprocess.PIPE) as p:
        def rpc(payload,notify=False):
            p.stdin.write((json.dumps(dict(jsonrpc="2.0",**payload))+"\n").encode())
            p.stdin.flush()
            if notify:return
            r=json.loads(p.stdout.readline())
            assert r["id"]==payload["id"] and "error" not in r,r.get("error")
            return r["result"]
        def call(name,fail=False,/,**args):
            r=rpc(dict(id="tool",method="tools/call",params=dict(name=name,arguments=args)))
            assert r['isError']==fail,r['content'][0]['text'][:400]
            return r["content"] if fail or name=="story_preview" else json.loads(r['content'][0]['text'])
        init=rpc(dict(id=0,method="initialize",params=dict(protocolVersion="2025-11-25",capabilities={},clientInfo=dict(name="check",version="1"))))
        assert init["protocolVersion"]=="2025-11-25"
        rpc(dict(method="notifications/initialized"),True)
        assert len(rpc(dict(id=2,method="tools/list"))["tools"])==14
        assert rpc(dict(id=3,method="ping"))=={}
        test(call)
        p.stdin.close()
        assert p.wait(timeout=8)==0

def readonly(call):
    assert not call('status')['writes']
    call('story_delete',True,slot=1,revision="readonly",confirm="readonly")
    assert not call('saves')['connected']
    assert len(call('story_options')['places'])==65
    stories=call('story_list')['stories']
    assert len(stories)==40
    target=next((s['slot'] for s in stories if s.get("empty")),1)
    slot=call('story_read',slot=target)
    spec=dict(slot=target,book=slot['book'],revision=slot['revision'])
    spec['book']['Title']='읽기 전용 검증' 
    plan=call('story_write',**spec)
    call('story_write',True,**spec,confirm=plan["token"])
    for mode in ['choice','resultB']:
        reply=call('story_preview',book=slot['book'],mode=mode,season='겨울',night=True)
        assert base64.b64decode(reply[1]["data"]).startswith(b"\x89PNG")
    call('search',True,save='../savedataPK05KR.bin')
    call('search',True,limit=500)
    call('search',True,path='..')
    assert call('search',query="거리 배율")["total"]==4

def write(call):
    def change(found,value):
        return dict(revision=found['revision'],changes=[dict(id=found['rows'][0]['id'],value=value)])
    found=call('search',query="거리 배율")
    patch=change(found,"1.21")
    call('patch',True,**change(found,"999"))
    call('patch',True,**patch,confirm="no")
    token=call('patch',**patch)['token']
    assert call('search',query="거리 배율")==found
    call('patch',True,**change(found,"1.22"),confirm=token)
    saved=call('patch',**patch,confirm=token)
    assert saved['applied'] and (Path(saved['backup'])/"changes.json").exists()
    assert call('search',query="거리 배율")['rows'][0]['value']=='1.21'
    call('patch',True,**patch,confirm=token)
    assert len(call('saves')['files'])==1
    name=sample.name
    rows=call('search',page="도시 자원·내정",save=name)
    new=str(int(rows['rows'][0]['value'])+1)
    edit=dict(save=name,**change(rows,new))
    state=call('search',page='위명·장수',query='Points',save=name)['rows'][0]
    edit['changes'].append(dict(id=state['id'],value=str(int(state['value'])+1)))
    plan=call('patch',**edit)
    call('patch',**edit,confirm=plan['token'])
    assert call('search',page="도시 자원·내정",save=name)['rows'][0]['value']==new
    assert call('search',page="위명·장수",query='Points',save=name)['rows'][0]['value']==edit['changes'][1]['value']
    first=call('story_read',slot=1)
    spec=dict(slot=1,book=first['book'],revision=first['revision'])
    spec["book"]["Title"]="연동 확인"
    result=call("story_write",**spec)
    call("story_write",**spec,confirm=result["token"])
    call("story_write",True,**spec,confirm=result["token"])
    other=call('story_read',slot=2)
    call('story_write',True,slot=2,book=spec["book"],revision=other["revision"])
    again=call("story_read",slot=1)
    assert again['book']['Title']=="연동 확인"
    again['book']["Stages"][0]["Hero"]=99999
    call("story_write",True,slot=1,revision=again['revision'],book=again['book'])
    again['book']["Stages"][0]["Hero"]=0
    again['book']['Title']="두 번째"
    edit=dict(slot=1,revision=again['revision'],book=again['book'])
    saved=call("story_write",**edit,confirm=call("story_write",**edit)['token'])
    target=call("story_read",slot=1)
    assert saved["backup"] and target["book"]["Title"]=="두 번째"
    call('story_delete',True,slot=0,revision=target['revision'])
    call('story_delete',True,slot=2,revision=other['revision'])
    call('story_delete',True,slot=1,revision=again['revision'])
    deletion=dict(slot=1,revision=target['revision'])
    plan=call('story_delete',**deletion)
    assert not plan['applied'] and not plan['backup'] and plan['title']=="두 번째"
    call('story_delete',True,**deletion,confirm=saved['token'])
    assert call('story_read',slot=1)==target

    # A reference added between review and confirmation must block deletion, even when disabled.
    dependent=other['book']
    dependent['Enabled']=False
    key="user."+target['book']['Id'].replace("-","")+".0"
    dependent['Stages'][0]['Rules']=[dict(Field="선행 연의전",Test="완료",Key=key)]
    def save_second():
        args=dict(slot=2,revision=call('story_read',slot=2)['revision'],book=dependent)
        call("story_write",**args,confirm=call("story_write",**args)['token'])
    save_second()
    assert '02번' in call('story_delete',True,**deletion,confirm=plan['token'])[0]['text']
    assert call('story_read',slot=1)==target
    dependent['Stages'][0]['Rules']=[]
    save_second()
    kept=call('story_read',slot=2)
    path=sandbox/'user-chronicles'/'01.json'
    before=path.read_bytes()
    cli=run('--mod',sandbox,'story_delete',data=deletion)
    assert cli==plan
    run('--mod',sandbox,'story_delete',data=dict(deletion,confirm=plan['token']),fail=True)
    deleted=call('story_delete',**deletion,confirm=plan['token'])
    assert deleted['applied'] and (Path(deleted['backup'])/'000.bak').read_bytes()==before
    assert not path.exists() and call('story_read',slot=1)['empty']
    assert call('story_read',slot=2)==kept
    call('story_delete',True,**deletion,confirm=plan['token'])

def effects(call):
    options=call('effect_options')
    event=next(e['index'] for e in options['events'] if e['name']=='복병 탐지')
    spec=call('effect_options',event=event)
    nodes={n['Name']:n for n in spec['nodes']}
    morale=next(f for f in nodes['부대']['fields'] if f['name']=='전의')
    flow=dict(Units=[
        dict(Id=1,Kind=0,X=0,Y=0,A=event),
        dict(Id=2,Kind=nodes['조건 분기']['Kind'],X=600,Y=0),
        dict(Id=3,Kind=nodes['효과 반환']['Kind'],X=920,Y=0,B=1),
        dict(Id=4,Kind=nodes['부대']['Kind'],X=0,Y=240,Mask=morale['mask']),
        dict(Id=5,Kind=nodes['이상  ≥']['Kind'],X=310,Y=240,B=80)],
        Wires=[dict(From=a,Output=b,To=c,Input=d) for a,b,c,d in
               [(1,0,2,0),(4,morale['pin'],5,0),(5,0,2,1),(2,0,3,0)]])
    req=dict(revision=call('effect_list')['revision'],name='매의 눈',description='전의가 80 이상이면 복병을 탐지합니다.',flow=flow)
    call('effect_write',True,**dict(req,description=' '))
    call('effect_write',True,**dict(req,flow=dict(flow,Wires=[])))
    plan=call('effect_write',**req)
    assert not plan['applied'] and 'ambush_detection' in plan['after']
    if not call('status')['writes']:
        call('effect_write',True,**req,confirm=plan['token'])
        return
    call('effect_write',True,**dict(req,name='다른 효과'),confirm=plan['token'])
    result=call('effect_write',**req,confirm=plan['token'])
    assert Path(result['backup']).read_bytes()==b'-- manual\n'
    call('effect_write',True,**req,confirm=plan['token'])
    read=call('effect_read',id=result['id'])
    assert read['code']==plan['after']
    read.pop('code')
    read['flow']['Units'][4]['B']=90
    read['description']='전의가 90 이상이면 복병을 탐지합니다.'
    update=call('effect_write',**read)
    call('effect_write',**read,confirm=update['token'])
    assert call('effect_read',id=result['id'])['flow']==read['flow']
    assert len(call('effect_list')['effects'])==1

with tempfile.TemporaryDirectory() as folder:
    lua=Path(folder)/'scripts/mods/s8.lua-effect'
    lua.mkdir(parents=True)
    (lua/'mod.json').write_text('{}')
    (lua/'main.lua').write_bytes(b'-- manual\n')
    session(['--mod',folder],effects)
    session(['--mod',folder,'--allow-write'],effects)
    assert (lua/'main.lua').read_bytes().startswith(b'-- manual\n')

assert run('--mod',game,'search',data={"query":"거리 배율"})["total"]==4
session(["--mod",game],readonly)
print("PASS read-only CLI, MCP, preview")
with tempfile.TemporaryDirectory() as folder:
    root=Path(folder)
    sandbox=root/"game/scripts/mods/s8.pungun"
    sandbox.mkdir(parents=True)
    for file in ("mod.json","road-settings.json"):
        shutil.copyfile(mod/file,sandbox/file)
    for file in sample.parent.glob(sample.name+"*"):
        shutil.copyfile(file,root/file.name)
    session(["--mod",sandbox,"--saves",root,"--allow-write"],write)
print("PASS patch, backup, stale revision, paired save, stories and protected deletion")
