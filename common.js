{
  const b=document.querySelector('.burger'),m=document.querySelector('.menu');
  if(b&&m) b.addEventListener('click',()=>{const o=m.classList.toggle('open');b.setAttribute('aria-expanded',o);});
}
