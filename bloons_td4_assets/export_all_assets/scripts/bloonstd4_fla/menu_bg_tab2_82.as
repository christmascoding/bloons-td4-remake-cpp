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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1103")]
   public dynamic class menu_bg_tab2_82 extends MovieClip
   {
      
      public var trackpack:SimpleButton;
      
      public var track10:SimpleButton;
      
      public var track11:SimpleButton;
      
      public var trackselect10:SimpleButton;
      
      public var track5:SimpleButton;
      
      public var track13:SimpleButton;
      
      public var trackselect5:SimpleButton;
      
      public var trackselect11:SimpleButton;
      
      public var buyalltracks:SimpleButton;
      
      public var track7:SimpleButton;
      
      public var trackselect13:SimpleButton;
      
      public var trackselect7:SimpleButton;
      
      public var track8:SimpleButton;
      
      public var track9:SimpleButton;
      
      public var medal5:MovieClip;
      
      public var medal10:MovieClip;
      
      public var medal11:MovieClip;
      
      public var changetab_btn2:SimpleButton;
      
      public var medal7:MovieClip;
      
      public var changetab_btn3:SimpleButton;
      
      public var medal13:MovieClip;
      
      public var medal8:MovieClip;
      
      public var medal9:MovieClip;
      
      public var changetab_btn1:SimpleButton;
      
      public var trackselect9:SimpleButton;
      
      public var trackselect8:SimpleButton;
      
      public function menu_bg_tab2_82()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function doButtonUnlocks() : *
      {
         var _loc1_:int = 5;
         while(_loc1_ < 14)
         {
            if(!(_loc1_ == 6 || _loc1_ == 12))
            {
               if(parent.parent.NK_Items["track" + _loc1_] == 1)
               {
                  this["track" + _loc1_].visible = false;
               }
               else
               {
                  this["track" + _loc1_].visible = true;
                  this["track" + _loc1_].addEventListener(MouseEvent.CLICK,this.buyItemClick);
               }
            }
            _loc1_++;
         }
         if(parent.parent.NK_Items.trackpack == 1)
         {
            this.trackpack.visible = false;
         }
         else
         {
            this.trackpack.visible = true;
            this.trackpack.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
      }
      
      public function buyItemClick(param1:Event) : *
      {
         parent.parent.showItemStore(param1.target.name);
      }
      
      internal function frame1() : *
      {
      }
   }
}

