package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1693")]
   public dynamic class muteSnd_btn_444 extends MovieClip
   {
      
      public var newTransform:SoundTransform;
      
      public function muteSnd_btn_444()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2);
      }
      
      internal function frame1() : *
      {
         stop();
         this.newTransform = new SoundTransform(1,0);
         this.newTransform.volume = 0.5;
         SoundMixer.soundTransform = this.newTransform;
      }
      
      internal function frame2() : *
      {
         stop();
         this.newTransform = new SoundTransform(1,0);
         this.newTransform.volume = 0;
         SoundMixer.soundTransform = this.newTransform;
         parent.musbtn.gotoAndStop(2);
      }
   }
}

