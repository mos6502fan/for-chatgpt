use std::{collections::HashMap,env,fs,io::{self,Read}};
fn count_words(text:&str)->Vec<(String,usize)>{
 let mut counts=HashMap::<String,usize>::new();
 for word in text.split(|c:char|!c.is_alphanumeric()&&c!='\''){if !word.is_empty(){*counts.entry(word.to_lowercase()).or_default()+=1;}}
 let mut entries:Vec<_>=counts.into_iter().collect();entries.sort_by(|a,b|b.1.cmp(&a.1).then_with(||a.0.cmp(&b.0)));entries
}
fn main()->Result<(),Box<dyn std::error::Error>>{
 let args:Vec<String>=env::args().skip(1).collect();let mut text=String::new();
 if let Some(path)=args.first(){text=fs::read_to_string(path)?;}else{io::stdin().read_to_string(&mut text)?;}
 for(word,count)in count_words(&text).into_iter().take(20){println!("{count:>6}  {word}");}Ok(())
}
#[cfg(test)]mod tests{use super::*;#[test]fn counts_case_insensitively(){assert_eq!(count_words("Rust rust code!"),vec![("rust".into(),2),("code".into(),1)]);}}
