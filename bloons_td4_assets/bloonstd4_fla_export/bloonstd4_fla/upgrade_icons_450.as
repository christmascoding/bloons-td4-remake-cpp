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
   
   public dynamic class upgrade_icons_450 extends MovieClip
   {
      
      public var cantafford:MovieClip;
      
      public var hasbought:MovieClip;
      
      public var cost_txt:TextField;
      
      public function upgrade_icons_450()
      {
         super();
      }
      
      public function CheckAfford() : *
      {
         if(parent.parent.parent.CanAfford(this.upgrade))
         {
            this.cantafford.visible = false;
         }
         else
         {
            this.cantafford.visible = true;
         }
      }
   }
}

