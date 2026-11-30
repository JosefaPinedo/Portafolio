// cabecera
const hdr=document.querySelector('.top');
addEventListener('scroll',()=>hdr.classList.toggle('scrolled',scrollY>10),{passive:true});
// filtros
document.querySelectorAll('.chip').forEach(b=>b.addEventListener('click',()=>{
  document.querySelectorAll('.chip').forEach(c=>c.classList.toggle('on',c===b));
  const f=b.dataset.f;
  document.querySelectorAll('.card').forEach(c=>c.classList.toggle('hide',f!=='Todos'&&c.dataset.cat!==f));
}));
// aparición suave
const io=new IntersectionObserver(es=>es.forEach(e=>{if(e.isIntersecting){e.target.classList.add('in');io.unobserve(e.target)}}),{rootMargin:'0px 0px -8% 0px'});
document.querySelectorAll('.card,.g,.p-cover,.video').forEach(el=>{el.classList.add('reveal');io.observe(el)});
// visor de imágenes
const lb=document.querySelector('.lb');
if(lb){
  const links=[...document.querySelectorAll('.g')],img=lb.querySelector('img'),cnt=lb.querySelector('.lb-c');let i=0;
  const show=n=>{i=(n+links.length)%links.length;img.src=links[i].href;img.alt=links[i].querySelector('img').alt;cnt.textContent=(i+1)+' / '+links.length};
  const close=()=>{lb.hidden=true;document.body.style.overflow=''};
  links.forEach((a,n)=>a.addEventListener('click',ev=>{ev.preventDefault();show(n);lb.hidden=false;document.body.style.overflow='hidden'}));
  lb.querySelector('.lb-x').onclick=close;
  lb.querySelector('.lb-p').onclick=e=>{e.stopPropagation();show(i-1)};
  lb.querySelector('.lb-n').onclick=e=>{e.stopPropagation();show(i+1)};
  lb.addEventListener('click',e=>{if(e.target===lb)close()});
  addEventListener('keydown',e=>{if(lb.hidden)return;if(e.key==='Escape')close();if(e.key==='ArrowLeft')show(i-1);if(e.key==='ArrowRight')show(i+1)});
}
