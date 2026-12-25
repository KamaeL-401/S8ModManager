using Wind.Stories;

namespace Wind;

static class StoryStore
{
    internal static void Validate(string root,int slot,UserBook book){
        Dictionary<string,(UserBook Book,int Stage)> index=[];
        for(int i=1;i<=UserBook.Slots;i++){
            UserBook current;
            if(i==slot)current=book;
            else{
                var path=UserBook.FileAt(root,i);
                if(!File.Exists(path))continue;

                try{current=UserBook.Read(path,out _);}
                catch(Exception ex) when(ex is IOException or JsonException or InvalidDataException
                    or UnauthorizedAccessException){
                    continue;
                }

                Require(current.Id!=book.Id,"다른 각본과 고유 번호가 같습니다.");
                if(!current.Enabled)continue;
            }
            for(int j=0;j<current.Stages.Count;j++)index.TryAdd(current.Key(j),(current,j));
        }

        HashSet<string> active=[],finished=[];
        void Visit(string key){
            if(finished.Contains(key))return;
            if(!index.TryGetValue(key,out var node))
                throw new InvalidDataException("선행 연의전이 삭제되었거나 등록이 꺼져 있습니다.");
            if(!active.Add(key))
                throw new InvalidDataException($"선행 연의전 조건이 「{node.Book.Title}」에서 순환합니다.");

            if(node.Stage>0)Visit(node.Book.Key(node.Stage-1));
            foreach(var rule in node.Book.Stages[node.Stage].Rules)
                if(rule.Field=="선행 연의전")Visit(rule.Key);
            active.Remove(key);
            finished.Add(key);
        }

        Visit(book.Key(book.Stages.Count-1));
    }

    internal static UserBook CheckDeletion(string root,int slot,byte[] original){
        var saved=UserBook.Read(UserBook.FileAt(root,slot),out var current);
        Require(original.SequenceEqual(current),"외부에서 각본이 변경되었습니다. 다시 열어 주세요.");
        string prefix=$"user.{saved.Id:N}.";
        List<string> dependent=[];

        for(int i=1;i<=UserBook.Slots;i++){
            if(i==slot)continue;

            string path=UserBook.FileAt(root,i);
            UserBook other;

            try{other=UserBook.Read(path,out _);}
            catch(FileNotFoundException){continue;}
            catch(Exception ex) when(ex is IOException or JsonException or InvalidDataException
                or UnauthorizedAccessException){
                throw new InvalidDataException(
                    $"연의전 {i:D2}번 각본의 선행 조건을 확인할 수 없습니다.\n{ex.Message}",ex);
            }

            // A disabled book can be enabled again, so protect its references too.
            if(other.Stages.Any(s=>
                s.Rules.Any(r=>r.Field=="선행 연의전" && r.Key.StartsWith(prefix,StringComparison.OrdinalIgnoreCase))))
                dependent.Add($"연의전 {i:D2}번 「{other.Title}」");
        }

        Require(dependent.Count==0,
            "다음 각본에서 선행 연의전 조건을 먼저 변경해 주세요.\n"+string.Join("\n",dependent));
        return saved;
    }

    internal static string Delete(string root,int slot,byte[] original)=>Transactions.WithWriteLock(()=>{
        CheckDeletion(root,slot,original);
        return Transactions.DeleteStory(root,slot,original);
    });

    internal static string? Save(string root,int slot,UserBook book,byte[] bytes,byte[]? original)=>
        Transactions.WithWriteLock(()=>{
        Validate(root,slot,book);
        return Write(UserBook.FileAt(root,slot),bytes,original);
    });

    internal static string? Write(string path,byte[] bytes,byte[]? original){
        if(original==null){
            Directory.CreateDirectory(Path.GetDirectoryName(path)!);
            string temp=path+"."+Guid.NewGuid().ToString("N")+".tmp";

            try{
                File.WriteAllBytes(temp,bytes);
                File.Move(temp,path);
            }finally{if(File.Exists(temp))File.Delete(temp);}
        }else if(!bytes.SequenceEqual(original)){
            return Transactions.Replace(new(){{path,bytes}},new(){{path,original}},()=>{});
        }

        return null;
    }
}
