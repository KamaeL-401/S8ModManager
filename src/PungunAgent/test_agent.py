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

        init=rpc(dict(id=0,method="initialize",
            params=dict(protocolVersion="2025-11-25",capabilities={},clientInfo=dict(name="check",version="1"))))
        assert init["protocolVersion"]=="2025-11-25"
        rpc(dict(method="notifications/initialized"),True)
        assert len(rpc(dict(id=2,method="tools/list"))["tools"])==25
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
    found=call('officer_search',query='관우')
    call('officer_write',True,revision=found['revision'],changes=[dict(id='147',field='무력',value='98')],confirm='x')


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
    req=dict(revision=call('effect_list')['revision'],name='매의 눈',
        description='전의가 80 이상이면 복병을 탐지합니다.',flow=flow)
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


def confirmed(call,name,/,**args):
    plan=call(name,**args)
    assert not plan['applied'] and not plan.get('backup')
    done=call(name,**args,confirm=plan['token'])
    assert done['applied'] and done['token']==plan['token']
    call(name,True,**args,confirm=plan['token'])

    return done


def officers(call):
    options=call('officer_options')
    assert len(options['traits'])==70 and len(options['tactics'])==35 and len(options['skills'])==24
    old=call('officer_read',id='147')
    assert old['id']==147 and old['traits']=='의협, 거만' and old['tactics']['강격']==3 and old['fields']['성격']=='대담'
    assert call('officer_search',query='천하무쌍')['officers'][0]['name']=='여포'

    def edit(*rows):return dict(revision=old['revision'],changes=[dict(id=i,field=f,value=v) for i,f,v in rows])

    for bad in [('147','무력','101'),('147','없는 항목','1'),('147','강격','4'),('147','기재','의협, 의협'),
        ('147','기재','없는 기재'),
                ('147','기재','의협, 거만, 대덕, 복룡'),('147','생년','300'),('9999','무력','50'),('147','성격','용감'),
                ('147','무력','97')]:
        call('officer_write',True,**edit(bad))

    call('officer_write',True,**edit(('147','무력','98'),('관우','무력','99')))
    done=confirmed(call,'officer_write',
        **edit(('147','무력','98'),('147','성격','침착'),('147','흥미','술, 보물'),('147','강격','0'),
        ('147','낙뢰','2'),('147','경작','1'),('147','기재','의협, 천하무쌍, 거만'),('여포','기재','없음')))
    assert [d['name'] for d in done['diffs']]==['관우','여포'] and len(done['diffs'][0]['changes'])==7
    now=call('officer_read',id='147')
    assert now['traits']=='의협, 천하무쌍, 거만' and now['fields']['무력']=='98' and now['fields']['성격']=='침착' and now['interests']=='술, 보물'
    assert '강격' not in now['tactics'] and now['tactics']['낙뢰']==2 and now['skills']['경작']==1
    assert call('officer_read',id='여포')['traits']=='없음'
    changed={k for k in old['fields'] if old['fields'][k]!=now['fields'][k]}
    assert changed=={'무력','성격'}


def scenarios(call):
    listed=call('scenario_list')['scenarios']
    fact=next(s for s in listed if s['kind']=='사실' and s['year']==207)
    imagined=next(s for s in listed if s['kind']=='IF' and s['usableAsBase'])

    def rows(s,table,query=''):return call('scenario_search',scenario=s['id'],table=table,query=query)

    call('scenario_search',True,scenario=fact['id'],table='외교')
    call('scenario_menu',True,scenario=imagined['id'],show=False)
    call('scenario_delete',True,scenario=imagined['id'])
    assert '외교' in [t['table'] for t in call('scenario_options',scenario=imagined['id'])['tables']]

    # The new scenario starts from a chosen date and stays off the menu until asked.
    call('scenario_create',True,scenario=fact['id'],name='가'*24,description='')
    call('scenario_create',True,scenario=imagined['id'],name='시험',description='',year=300,month=1)
    made=confirmed(call,'scenario_create',scenario=fact['id'],name='에이전트 시험',description='첫 줄\n둘째 줄',
        year=208,month=3)['created']
    assert (made['year'],made['month'],made['kind'],made['inMenu'])==(208,3,'유저',False)
    town=rows(made,'도시','양양')
    lord=town['rows'][0]['values']['세력']
    capital=rows(made,'도시','허창')['rows'][0]['values']['세력']
    assert lord!=capital
    before=[r['id'] for r in rows(made,'장수','양양')['rows'] if r['values']['소속 세력']==lord]

    def write(*changes,fail=False,**more):
        args=dict(scenario=made['id'],revision=rows(made,'도시')['revision'],**more)
        if changes:args['changes']=list(changes)
        return call('scenario_write',True,**args) if fail else confirmed(call,'scenario_write',**args)

    for bad in [dict(table='도시',id='양양',values={'금':'-1'}),dict(table='도시',id='없는 도시',values={'금':'1'}),
        dict(table='도시',id='양양',values={'없음':'1'}),
                dict(table='도시',id='양양'),dict(table='도시',action='add',values={'금':'1'}),
                dict(table='도시',action='reset',id='양양'),
                dict(table='외교',action='add',values={'우호':'50'}),
                dict(table='장수',id='147',values={'소속 세력':'없음','신분':'태수'})]:
        write(bad,fail=True)

    done=write(dict(table='도시',action='owner_with_officers',id='양양',values={'세력':capital}),
        dict(table='도시',id='양양',values={'금':'12,345','치안':'77'}),
        dict(table='도시',id='52',values={'세력':capital,'병사':'5000'}),name='고친 이름',heroes='147, 440, 조조')
    town=rows(made,'도시','양양')['rows'][0]['values']
    assert (town['세력'],town['금'],town['치안'])==(capital,'12,345','77')
    added=rows(made,'도시','52')['rows'][0]['values']
    assert added['세력']==capital and added['병사']=='5,000'
    officer={r['id']:r['values'] for r in rows(made,'장수','양양')['rows']}
    assert before and any(officer[i]['소속 세력']==capital for i in before)
    assert done['about']=={'name':'고친 이름','description':'첫 줄\n둘째 줄','heroes':['관우','제갈량','조조']}
    forces=[r for r in rows(made,'세력')['rows']][:2]
    write(dict(table='외교',action='add',
        values={'세력':forces[0]['id'],'상대 세력':forces[1]['id'],'우호':'80','협정':'동맹'}),
        dict(table='장수',action='bring',id='147',city='허창'),dict(table='도시',action='reset',id='52'))
    assert rows(made,'장수','147')['rows'][0]['values']['소속 세력']==capital
    pact=next(r for r in rows(made,'외교')['rows'] if r['values']['우호']=='80' and r['values']['협정']=='동맹')
    write(dict(table='외교',action='delete',id=pact['id']))
    confirmed(call,'scenario_menu',scenario=made['id'],show=True)
    listed=call('scenario_list')['scenarios']
    assert next(s for s in listed if s['id']==made['id'])['inMenu']

    # Fact scenarios share one timeline, so the plan must name the others it touches.
    target=rows(fact,'도시','허창')
    plan=dict(scenario=fact['id'],revision=target['revision'],
        changes=[dict(table='도시',id='허창',values={'치안':'61'})])
    assert confirmed(call,'scenario_write',**plan)['diffs'][0]['name']=='허창'
    assert rows(fact,'도시','허창')['rows'][0]['values']['치안']=='61'
    call('scenario_write',True,**dict(plan,revision=target['revision']))
    call('scenario_write',True,scenario=fact['id'],revision=rows(fact,'도시')['revision'],name='바꾼 이름')
    gone=call('scenario_delete',scenario=made['id'])
    gone=call('scenario_delete',scenario=made['id'],confirm=gone['token'])
    assert gone['deleted'] and (Path(gone['backup'])/'000.bak').exists()
    assert made['id'] not in [s['id'] for s in call('scenario_list')['scenarios']]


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
with tempfile.TemporaryDirectory() as folder:
    # Only the files these tools read, so the installed game is never written.
    copy=Path(folder)
    sandbox=copy/"scripts/mods/s8.pungun"
    for file in [game/"0010_PK/fixdata.bin",*(game/"0010_PK").glob("scenario???.bin"),game/"0001_PK_KR/data_msg.bin",
        game/"0001_PK_KR/GameMsg.bin",
                 mod/"mod.json",mod/"cities.json",mod/"road-settings.json"]:
        target=copy/file.relative_to(game)
        target.parent.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(file,target)

    session(["--mod",sandbox,"--allow-write"],officers)
    print("PASS officers")
    session(["--mod",sandbox,"--allow-write"],scenarios)

print("PASS scenarios")
