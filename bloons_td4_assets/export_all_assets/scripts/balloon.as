package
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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol806")]
   public dynamic class balloon extends MovieClip
   {
      
      public var inner:MovieClip;
      
      public function balloon()
      {
         super();
         addFrameScript(0,this.frame1,96,this.frame97,97,this.frame98,101,this.frame102);
      }
      
      public function Pop() : *
      {
         gotoAndPlay("pop");
      }
      
      internal function frame1() : *
      {
      }
      
      internal function frame97() : *
      {
         gotoAndPlay(1);
      }
      
      internal function frame98() : *
      {
         popped = true;
      }
      
      internal function frame102() : *
      {
         _visible = false;
      }
   }
}

