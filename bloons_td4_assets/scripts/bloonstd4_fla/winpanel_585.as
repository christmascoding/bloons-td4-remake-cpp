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
   import mochi.as3.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2196")]
   public dynamic class winpanel_585 extends MovieClip
   {
      
      public var greyout:SimpleButton;
      
      public var inner:MovieClip;
      
      public function winpanel_585()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,46,this.frame47,92,this.frame93);
      }
      
      internal function frame1() : *
      {
         stop();
         visible = false;
      }
      
      internal function frame2() : *
      {
         visible = true;
         this.inner.inner.msg_txt.text = "You passed this track on " + parent.diff;
      }
      
      internal function frame47() : *
      {
         stop();
      }
      
      internal function frame93() : *
      {
         parent.mainmenu.visible = true;
         MochiEvents.endPlay();
         parent.Init();
         visible = false;
      }
   }
}

