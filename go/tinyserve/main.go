package main
import("flag";"log";"net/http";"os";"path/filepath")
func main(){
 root:=flag.String("root",".","directory to serve");addr:=flag.String("addr",":8080","listen address");flag.Parse()
 absolute,err:=filepath.Abs(*root);if err!=nil{log.Fatal(err)}
 info,err:=os.Stat(absolute);if err!=nil||!info.IsDir(){log.Fatalf("root is not a directory: %s",absolute)}
 mux:=http.NewServeMux();mux.Handle("/",http.FileServer(http.Dir(absolute)))
 log.Printf("serving %s at http://localhost%s",absolute,*addr);log.Fatal(http.ListenAndServe(*addr,mux))
}
